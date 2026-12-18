#pragma once

#include "Contact.h"
#include <optional>
#include <vector>

class IContactRepository {
public:
    virtual ~IContactRepository() = default;

    virtual std::vector<Contact> loadAll() = 0;
    virtual Contact add(const Contact& contact) = 0;
    virtual bool update(const Contact& contact) = 0;
    virtual bool remove(int id) = 0;
    virtual std::optional<Contact> findById(int id) = 0;
};
