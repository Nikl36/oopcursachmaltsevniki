#include "ConsoleApp.h"

#include <iostream>

namespace {
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::string s = readLine(prompt);
        try {
            return std::stoi(s);
        } catch (...) {
            std::cout << "Введите целое число.\n";
        }
    }
}

std::vector<PhoneNumber> readPhones(bool requiredFirst) {
    std::vector<PhoneNumber> phones;
    while (true) {
        if (!requiredFirst && !phones.empty()) {
            std::string more = readLine("Добавить ещё телефон? (y/n): ");
            if (more != "y" && more != "Y") break;
        }
        std::cout << "Тип телефона (1 - рабочий, 2 - домашний, 3 - служебный): ";
        std::string tStr;
        std::getline(std::cin, tStr);
        PhoneType type;
        if (!phoneTypeFromString(tStr, type)) {
            std::cout << "Неверный тип, пропускаем.\n";
            if (requiredFirst && phones.empty()) continue;
            break;
        }
        std::string raw = readLine("Номер телефона: ");
        phones.push_back(PhoneNumber{type, raw});
        if (requiredFirst && phones.size() >= 1) {
            requiredFirst = false;
        }
    }
    return phones;
}
} // namespace

ConsoleApp::ConsoleApp(PhoneBookService& service) : service_(service) {}

void ConsoleApp::printContacts(const std::vector<Contact>& contacts) const {
    if (contacts.empty()) {
        std::cout << "Список пуст.\n";
        return;
    }
    for (const auto& c : contacts) {
        std::cout << "[" << c.id << "] "
                  << c.lastName << " " << c.firstName << " " << c.middleName
                  << " | " << c.birthDate
                  << " | " << c.email
                  << " | " << c.address << "\n";
        for (const auto& p : c.phones) {
            std::cout << "    - (" << phoneTypeToString(p.type) << ") " << p.raw << "\n";
        }
    }
}

void ConsoleApp::handleAdd() {
    Contact c;
    c.lastName = readLine("Фамилия*: ");
    c.firstName = readLine("Имя*: ");
    c.middleName = readLine("Отчество: ");
    c.address = readLine("Адрес*: ");
    c.birthDate = readLine("Дата рождения (YYYY-MM-DD)*: ");
    c.email = readLine("Email*: ");
    c.phones = readPhones(true);

    std::string err;
    if (service_.addContact(c, err)) {
        std::cout << "Контакт добавлен.\n";
    } else {
        std::cout << "Ошибка: " << err << "\n";
    }
}

void ConsoleApp::handleEdit() {
    int id = readInt("ID контакта для редактирования: ");
    auto existing = service_.listContacts();
    Contact target;
    bool found = false;
    for (const auto& c : existing) {
        if (c.id == id) {
            target = c;
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "Контакт не найден.\n";
        return;
    }

    auto updateIfNotEmpty = [](const std::string& prompt, std::string& field) {
        std::string v = readLine(prompt);
        if (!v.empty()) field = v;
    };

    updateIfNotEmpty("Фамилия [" + target.lastName + "]: ", target.lastName);
    updateIfNotEmpty("Имя [" + target.firstName + "]: ", target.firstName);
    updateIfNotEmpty("Отчество [" + target.middleName + "]: ", target.middleName);
    updateIfNotEmpty("Адрес [" + target.address + "]: ", target.address);
    updateIfNotEmpty("Дата рождения [" + target.birthDate + "]: ", target.birthDate);
    updateIfNotEmpty("Email [" + target.email + "]: ", target.email);

    std::string replacePhones = readLine("Перезаписать телефоны? (y/n): ");
    if (replacePhones == "y" || replacePhones == "Y") {
        target.phones = readPhones(true);
    }

    std::string err;
    if (service_.editContact(target, err)) {
        std::cout << "Контакт обновлён.\n";
    } else {
        std::cout << "Ошибка: " << err << "\n";
    }
}

void ConsoleApp::handleDelete() {
    int id = readInt("ID контакта для удаления: ");
    if (service_.deleteContact(id)) {
        std::cout << "Удалено.\n";
    } else {
        std::cout << "Контакт не найден.\n";
    }
}

void ConsoleApp::handleSearch() {
    std::string q = readLine("Строка поиска: ");
    printContacts(service_.search(q));
}

void ConsoleApp::handleSort() {
    std::cout << "Поле (1-ID, 2-Фамилия, 3-Имя, 4-Дата рождения, 5-Email): ";
    int f = readInt("");
    SortField field = SortField::Id;
    if (f == 2) field = SortField::LastName;
    else if (f == 3) field = SortField::FirstName;
    else if (f == 4) field = SortField::BirthDate;
    else if (f == 5) field = SortField::Email;

    std::string dir = readLine("Порядок (asc/desc): ");
    bool asc = (dir != "desc");
    printContacts(service_.listContacts(field, asc));
}

void ConsoleApp::run() {
    while (true) {
        std::cout << "\n1. Показать все\n2. Добавить\n3. Редактировать\n"
                  << "4. Удалить\n5. Поиск\n6. Сортировка\n0. Выход\n";
        int cmd = readInt("> ");
        switch (cmd) {
            case 1: printContacts(service_.listContacts()); break;
            case 2: handleAdd(); break;
            case 3: handleEdit(); break;
            case 4: handleDelete(); break;
            case 5: handleSearch(); break;
            case 6: handleSort(); break;
            case 0: return;
            default: std::cout << "Неизвестная команда.\n"; break;
        }
    }
}
