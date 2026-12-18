#pragma once

#include "../core/PhoneBookService.h"

class ConsoleApp {
public:
    explicit ConsoleApp(PhoneBookService& service);
    void run();

private:
    PhoneBookService& service_;

    void printContacts(const std::vector<Contact>& contacts) const;
    void handleAdd();
    void handleEdit();
    void handleDelete();
    void handleSearch();
    void handleSort();
};
