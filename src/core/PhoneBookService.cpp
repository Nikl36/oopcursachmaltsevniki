#include "PhoneBookService.h"
#include "Validator.h"

#include <algorithm>
#include <cctype>

namespace {
std::string toLower(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}
} // namespace

PhoneBookService::PhoneBookService(std::shared_ptr<IContactRepository> repo)
    : repo_(std::move(repo)) {}

bool PhoneBookService::validateAndNormalize(Contact& c, std::string& error) {
    c.lastName = Validator::trim(c.lastName);
    c.firstName = Validator::trim(c.firstName);
    c.middleName = Validator::trim(c.middleName);
    c.address = Validator::trim(c.address);
    c.birthDate = Validator::trim(c.birthDate);
    c.email = Validator::normalizeEmail(c.email);

    if (!Validator::isValidNamePart(c.lastName, true)) {
        error = "Некорректная фамилия";
        return false;
    }
    if (!Validator::isValidNamePart(c.firstName, true)) {
        error = "Некорректное имя";
        return false;
    }
    if (!Validator::isValidNamePart(c.middleName, false)) {
        error = "Некорректное отчество";
        return false;
    }
    if (c.address.empty()) {
        error = "Адрес не может быть пустым";
        return false;
    }
    if (!Validator::isValidBirthDate(c.birthDate)) {
        error = "Некорректная дата рождения (ожидается YYYY-MM-DD < текущей даты)";
        return false;
    }
    if (!Validator::isValidEmail(c.email)) {
        error = "Некорректный email";
        return false;
    }
    if (c.phones.empty()) {
        error = "Нужен хотя бы один телефонный номер";
        return false;
    }

    for (auto& p : c.phones) {
        p.raw = Validator::trim(p.raw);
        if (!Validator::isValidPhone(p.raw)) {
            error = "Некорректный формат телефона: " + p.raw;
            return false;
        }
    }
    return true;
}

bool PhoneBookService::addContact(Contact contact, std::string& error) {
    if (!validateAndNormalize(contact, error)) {
        return false;
    }
    repo_->add(contact);
    return true;
}

bool PhoneBookService::editContact(Contact contact, std::string& error) {
    if (contact.id <= 0) {
        error = "Некорректный ID контакта";
        return false;
    }
    if (!validateAndNormalize(contact, error)) {
        return false;
    }
    if (!repo_->update(contact)) {
        error = "Контакт не найден";
        return false;
    }
    return true;
}

bool PhoneBookService::deleteContact(int id) {
    return repo_->remove(id);
}

std::vector<Contact> PhoneBookService::listContacts(SortField sortBy, bool ascending) const {
    auto list = repo_->loadAll();
    std::sort(list.begin(), list.end(), [&](const Contact& a, const Contact& b) {
        bool less = false;
        switch (sortBy) {
            case SortField::Id:        less = a.id < b.id; break;
            case SortField::LastName:  less = toLower(a.lastName) < toLower(b.lastName); break;
            case SortField::FirstName: less = toLower(a.firstName) < toLower(b.firstName); break;
            case SortField::BirthDate: less = a.birthDate < b.birthDate; break;
            case SortField::Email:     less = toLower(a.email) < toLower(b.email); break;
        }
        return ascending ? less : !less;
    });
    return list;
}

std::vector<Contact> PhoneBookService::search(const std::string& query) const {
    std::string q = toLower(Validator::trim(query));
    auto list = repo_->loadAll();
    if (q.empty()) return list;

    std::vector<Contact> result;
    for (const auto& c : list) {
        bool match =
            toLower(c.lastName).find(q) != std::string::npos ||
            toLower(c.firstName).find(q) != std::string::npos ||
            toLower(c.middleName).find(q) != std::string::npos ||
            toLower(c.address).find(q) != std::string::npos ||
            toLower(c.email).find(q) != std::string::npos ||
            c.birthDate.find(q) != std::string::npos;

        if (!match) {
            for (const auto& p : c.phones) {
                if (toLower(p.raw).find(q) != std::string::npos) {
                    match = true;
                    break;
                }
            }
        }
        if (match) result.push_back(c);
    }
    return result;
}
