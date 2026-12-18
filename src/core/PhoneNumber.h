#pragma once

#include <string>

enum class PhoneType {
    Work,
    Home,
    Service
};

struct PhoneNumber {
    PhoneType type = PhoneType::Home;
    std::string raw;
};

std::string phoneTypeToString(PhoneType type);
bool phoneTypeFromString(const std::string& str, PhoneType& out);
