#pragma once

#include "../core/Contact.h"
#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QLineEdit>
#include <QListWidget>

class ContactDialog : public QDialog {
    Q_OBJECT
public:
    explicit ContactDialog(QWidget* parent = nullptr, const Contact* existing = nullptr);

    Contact resultContact() const;

private slots:
    void onAddPhone();
    void onRemovePhone();
    void onAccept();

private:
    int contactId_ = 0;
    QLineEdit* lastNameEdit_;
    QLineEdit* firstNameEdit_;
    QLineEdit* middleNameEdit_;
    QLineEdit* addressEdit_;
    QDateEdit* birthDateEdit_;
    QLineEdit* emailEdit_;
    QComboBox* phoneTypeCombo_;
    QLineEdit* phoneNumberEdit_;
    QListWidget* phonesList_;
    std::vector<PhoneNumber> phones_;

    void refreshPhonesList();
};
