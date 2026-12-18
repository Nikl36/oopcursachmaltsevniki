#pragma once

#include "Contact.h"
#include "IContactRepository.h"
#include <memory>
#include <string>
#include <vector>

enum class SortField {
    Id,
    LastName,
    FirstName,
    BirthDate,
    Email
};

class PhoneBookService {
public:
    explicit PhoneBookService(std::shared_ptr<IContactRepository> repo);

    bool addContact(Contact contact, std::string& error);
    bool editContact(Contact contact, std::string& error);
    bool deleteContact(int id);

    std::vector<Contact> listContacts(SortField sortBy = SortField::Id, bool ascending = true) const;
    std::vector<Contact> search(const std::string& query) const;

private:
    std::shared_ptr<IContactRepository> repo_;

    static bool validateAndNormalize(Contact& c, std::string& error);
};
