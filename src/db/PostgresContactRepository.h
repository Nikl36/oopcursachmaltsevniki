#pragma once

#include "../core/IContactRepository.h"
#include <QSqlDatabase>
#include <QString>

struct PostgresConfig {
    QString host = "127.0.0.1";
    int port = 5432;
    QString dbName = "phonebook";
    QString user = "postgres";
    QString password;
};

class PostgresContactRepository : public IContactRepository {
public:
    explicit PostgresContactRepository(PostgresConfig cfg, QString connectionName = "phonebook_pg");
    ~PostgresContactRepository() override;

    bool connect(QString& error);

    std::vector<Contact> loadAll() override;
    Contact add(const Contact& contact) override;
    bool update(const Contact& contact) override;
    bool remove(int id) override;
    std::optional<Contact> findById(int id) override;

private:
    PostgresConfig cfg_;
    QString connectionName_;
    QSqlDatabase db_;

    void loadPhonesForContact(Contact& contact) const;
    bool savePhonesForContact(int contactId, const std::vector<PhoneNumber>& phones) const;
};
