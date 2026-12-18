#include "ContactDialog.h"
#include "../core/Validator.h"

#include <QDate>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

ContactDialog::ContactDialog(QWidget* parent, const Contact* existing)
    : QDialog(parent) {
    setWindowTitle(existing ? "Редактировать контакт" : "Новый контакт");
    resize(460, 420);

    auto* mainLayout = new QVBoxLayout(this);
    auto* form = new QFormLayout();

    lastNameEdit_ = new QLineEdit(this);
    firstNameEdit_ = new QLineEdit(this);
    middleNameEdit_ = new QLineEdit(this);
    addressEdit_ = new QLineEdit(this);
    birthDateEdit_ = new QDateEdit(this);
    birthDateEdit_->setCalendarPopup(true);
    birthDateEdit_->setDisplayFormat("yyyy-MM-dd");
    birthDateEdit_->setMaximumDate(QDate::currentDate().addDays(-1));
    birthDateEdit_->setDate(QDate(2000, 1, 1));

    emailEdit_ = new QLineEdit(this);

    form->addRow("Фамилия*:", lastNameEdit_);
    form->addRow("Имя*:", firstNameEdit_);
    form->addRow("Отчество:", middleNameEdit_);
    form->addRow("Адрес*:", addressEdit_);
    form->addRow("Дата рождения*:", birthDateEdit_);
    form->addRow("Email*:", emailEdit_);
    mainLayout->addLayout(form);

    mainLayout->addWidget(new QLabel("Телефоны (минимум 1)*:", this));
    phonesList_ = new QListWidget(this);
    mainLayout->addWidget(phonesList_);

    auto* phoneRow = new QHBoxLayout();
    phoneTypeCombo_ = new QComboBox(this);
    phoneTypeCombo_->addItem("Рабочий", static_cast<int>(PhoneType::Work));
    phoneTypeCombo_->addItem("Домашний", static_cast<int>(PhoneType::Home));
    phoneTypeCombo_->addItem("Служебный", static_cast<int>(PhoneType::Service));
    phoneNumberEdit_ = new QLineEdit(this);
    phoneNumberEdit_->setPlaceholderText("+7(812)123-45-67");

    auto* addBtn = new QPushButton("Добавить", this);
    auto* delBtn = new QPushButton("Удалить", this);
    phoneRow->addWidget(phoneTypeCombo_);
    phoneRow->addWidget(phoneNumberEdit_);
    phoneRow->addWidget(addBtn);
    phoneRow->addWidget(delBtn);
    mainLayout->addLayout(phoneRow);

    connect(addBtn, &QPushButton::clicked, this, &ContactDialog::onAddPhone);
    connect(delBtn, &QPushButton::clicked, this, &ContactDialog::onRemovePhone);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &ContactDialog::onAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    mainLayout->addWidget(buttons);

    if (existing) {
        contactId_ = existing->id;
        lastNameEdit_->setText(QString::fromStdString(existing->lastName));
        firstNameEdit_->setText(QString::fromStdString(existing->firstName));
        middleNameEdit_->setText(QString::fromStdString(existing->middleName));
        addressEdit_->setText(QString::fromStdString(existing->address));
        QDate d = QDate::fromString(QString::fromStdString(existing->birthDate), "yyyy-MM-dd");
        if (d.isValid()) birthDateEdit_->setDate(d);
        emailEdit_->setText(QString::fromStdString(existing->email));
        phones_ = existing->phones;
        refreshPhonesList();
    }
}

void ContactDialog::refreshPhonesList() {
    phonesList_->clear();
    for (const auto& p : phones_) {
        phonesList_->addItem(QString("[%1] %2")
                                .arg(QString::fromStdString(phoneTypeToString(p.type)))
                                .arg(QString::fromStdString(p.raw)));
    }
}

void ContactDialog::onAddPhone() {
    std::string raw = phoneNumberEdit_->text().toStdString();
    if (!Validator::isValidPhone(raw)) {
        QMessageBox::warning(this, "Ошибка", "Некорректный формат телефона.");
        return;
    }
    auto type = static_cast<PhoneType>(phoneTypeCombo_->currentData().toInt());
    phones_.push_back(PhoneNumber{type, Validator::trim(raw)});
    phoneNumberEdit_->clear();
    refreshPhonesList();
}

void ContactDialog::onRemovePhone() {
    int row = phonesList_->currentRow();
    if (row >= 0 && row < static_cast<int>(phones_.size())) {
        phones_.erase(phones_.begin() + row);
        refreshPhonesList();
    }
}

void ContactDialog::onAccept() {
    if (phones_.empty()) {
        QMessageBox::warning(this, "Ошибка", "Добавьте хотя бы один телефон.");
        return;
    }
    accept();
}

Contact ContactDialog::resultContact() const {
    Contact c;
    c.id = contactId_;
    c.lastName = lastNameEdit_->text().toStdString();
    c.firstName = firstNameEdit_->text().toStdString();
    c.middleName = middleNameEdit_->text().toStdString();
    c.address = addressEdit_->text().toStdString();
    c.birthDate = birthDateEdit_->date().toString("yyyy-MM-dd").toStdString();
    c.email = emailEdit_->text().toStdString();
    c.phones = phones_;
    return c;
}
