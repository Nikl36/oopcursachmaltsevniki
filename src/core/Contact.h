#pragma once

#include "PhoneNumber.h"
#include <string>
#include <vector>

struct Contact {
    int id = 0;
    std::string lastName;
    std::string firstName;
    std::string middleName;
    std::string address;
    std::string birthDate;
    std::string email;
    std::vector<PhoneNumber> phones;
};
