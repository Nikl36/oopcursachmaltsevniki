#include "PostgresContactRepository.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

PostgresContactRepository::PostgresContactRepository(PostgresConfig cfg, QString connectionName)
    : cfg_(std::move(cfg)), connectionName_(std::move(connectionName)) {}

PostgresContactRepository::~PostgresContactRepository() {
    if (db_.isOpen()) {
        db_.close();
    }
    if (QSqlDatabase::contains(connectionName_)) {
        QSqlDatabase::removeDatabase(connectionName_);
    }
}

bool PostgresContactRepository::connect(QString& error) {
    if (QSqlDatabase::contains(connectionName_)) {
        db_ = QSqlDatabase::database(connectionName_);
    } else {
        db_ = QSqlDatabase::addDatabase("QPSQL", connectionName_);
    }

    db_.setHostName(cfg_.host);
    db_.setPort(cfg_.port);
    db_.setDatabaseName(cfg_.dbName);
    db_.setUserName(cfg_.user);
    db_.setPassword(cfg_.password);

    if (!db_.open()) {
        error = db_.lastError().text();
        return false;
    }

    QSqlQuery q(db_);
    const char* createContacts = R"(
        CREATE TABLE IF NOT EXISTS contacts (
            id SERIAL PRIMARY KEY,
            last_name TEXT NOT NULL,
            first_name TEXT NOT NULL,
            middle_name TEXT NOT NULL DEFAULT '',
            address TEXT NOT NULL,
            birth_date TEXT NOT NULL,
            email TEXT NOT NULL
        )
    )";
    if (!q.exec(createContacts)) {
        error = q.lastError().text();
        return false;
    }

    const char* createPhones = R"(
        CREATE TABLE IF NOT EXISTS contact_phones (
            id SERIAL PRIMARY KEY,
            contact_id INTEGER NOT NULL REFERENCES contacts(id) ON DELETE CASCADE,
            phone_type TEXT NOT NULL,
            phone_raw TEXT NOT NULL
        )
    )";
    if (!q.exec(createPhones)) {
        error = q.lastError().text();
        return false;
    }
    return true;
}

void PostgresContactRepository::loadPhonesForContact(Contact& contact) const {
    QSqlQuery pq(db_);
    pq.prepare("SELECT phone_type, phone_raw FROM contact_phones WHERE contact_id = :id ORDER BY id");
    pq.bindValue(":id", contact.id);
    if (!pq.exec()) return;

    contact.phones.clear();
    while (pq.next()) {
        PhoneType type;
        if (!phoneTypeFromString(pq.value(0).toString().toStdString(), type)) {
            type = PhoneType::Home;
        }
        contact.phones.push_back(PhoneNumber{type, pq.value(1).toString().toStdString()});
    }
}

bool PostgresContactRepository::savePhonesForContact(int contactId, const std::vector<PhoneNumber>& phones) const {
    QSqlQuery del(db_);
    del.prepare("DELETE FROM contact_phones WHERE contact_id = :id");
    del.bindValue(":id", contactId);
    if (!del.exec()) return false;

    QSqlQuery ins(db_);
    ins.prepare("INSERT INTO contact_phones (contact_id, phone_type, phone_raw) VALUES (:cid, :type, :raw)");
    for (const auto& p : phones) {
        ins.bindValue(":cid", contactId);
        ins.bindValue(":type", QString::fromStdString(phoneTypeToString(p.type)));
        ins.bindValue(":raw", QString::fromStdString(p.raw));
        if (!ins.exec()) return false;
    }
    return true;
}

std::vector<Contact> PostgresContactRepository::loadAll() {
    std::vector<Contact> result;
    if (!db_.isOpen()) return result;

    QSqlQuery q(db_);
    if (!q.exec("SELECT id, last_name, first_name, middle_name, address, birth_date, email FROM contacts ORDER BY id")) {
        return result;
    }

    while (q.next()) {
        Contact c;
        c.id = q.value(0).toInt();
        c.lastName = q.value(1).toString().toStdString();
        c.firstName = q.value(2).toString().toStdString();
        c.middleName = q.value(3).toString().toStdString();
        c.address = q.value(4).toString().toStdString();
        c.birthDate = q.value(5).toString().toStdString();
        c.email = q.value(6).toString().toStdString();
        loadPhonesForContact(c);
        result.push_back(std::move(c));
    }
    return result;
}

Contact PostgresContactRepository::add(const Contact& contact) {
    Contact created = contact;
    if (!db_.isOpen()) return created;

    db_.transaction();
    QSqlQuery q(db_);
    q.prepare(R"(
        INSERT INTO contacts (last_name, first_name, middle_name, address, birth_date, email)
        VALUES (:ln, :fn, :mn, :addr, :bd, :email)
        RETURNING id
    )");
    q.bindValue(":ln", QString::fromStdString(contact.lastName));
    q.bindValue(":fn", QString::fromStdString(contact.firstName));
    q.bindValue(":mn", QString::fromStdString(contact.middleName));
    q.bindValue(":addr", QString::fromStdString(contact.address));
    q.bindValue(":bd", QString::fromStdString(contact.birthDate));
    q.bindValue(":email", QString::fromStdString(contact.email));

    if (!q.exec() || !q.next()) {
        db_.rollback();
        return created;
    }
    created.id = q.value(0).toInt();

    if (!savePhonesForContact(created.id, contact.phones)) {
        db_.rollback();
        return created;
    }
    db_.commit();
    return created;
}

bool PostgresContactRepository::update(const Contact& contact) {
    if (!db_.isOpen()) return false;

    db_.transaction();
    QSqlQuery q(db_);
    q.prepare(R"(
        UPDATE contacts
        SET last_name = :ln, first_name = :fn, middle_name = :mn,
            address = :addr, birth_date = :bd, email = :email
        WHERE id = :id
    )");
    q.bindValue(":id", contact.id);
    q.bindValue(":ln", QString::fromStdString(contact.lastName));
    q.bindValue(":fn", QString::fromStdString(contact.firstName));
    q.bindValue(":mn", QString::fromStdString(contact.middleName));
    q.bindValue(":addr", QString::fromStdString(contact.address));
    q.bindValue(":bd", QString::fromStdString(contact.birthDate));
    q.bindValue(":email", QString::fromStdString(contact.email));

    if (!q.exec() || q.numRowsAffected() == 0) {
        db_.rollback();
        return false;
    }
    if (!savePhonesForContact(contact.id, contact.phones)) {
        db_.rollback();
        return false;
    }
    db_.commit();
    return true;
}

bool PostgresContactRepository::remove(int id) {
    if (!db_.isOpen()) return false;

    QSqlQuery q(db_);
    q.prepare("DELETE FROM contacts WHERE id = :id");
    q.bindValue(":id", id);
    return q.exec() && q.numRowsAffected() > 0;
}

std::optional<Contact> PostgresContactRepository::findById(int id) {
    if (!db_.isOpen()) return std::nullopt;

    QSqlQuery q(db_);
    q.prepare("SELECT id, last_name, first_name, middle_name, address, birth_date, email FROM contacts WHERE id = :id");
    q.bindValue(":id", id);
    if (!q.exec() || !q.next()) return std::nullopt;

    Contact c;
    c.id = q.value(0).toInt();
    c.lastName = q.value(1).toString().toStdString();
    c.firstName = q.value(2).toString().toStdString();
    c.middleName = q.value(3).toString().toStdString();
    c.address = q.value(4).toString().toStdString();
    c.birthDate = q.value(5).toString().toStdString();
    c.email = q.value(6).toString().toStdString();
    loadPhonesForContact(c);
    return c;
}
