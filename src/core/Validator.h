#pragma once

#include <string>

class Validator {
public:
    static std::string trim(const std::string& s);
    static std::string normalizeEmail(const std::string& email);

    static bool isValidNamePart(const std::string& value, bool required);
    static bool isValidPhone(const std::string& phone);
    static bool isValidBirthDate(const std::string& date);
    static bool isValidEmail(const std::string& email);
};
