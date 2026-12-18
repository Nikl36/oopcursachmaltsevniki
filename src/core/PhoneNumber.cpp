#include "PhoneNumber.h"

std::string phoneTypeToString(PhoneType type) {
    switch (type) {
        case PhoneType::Work:    return "work";
        case PhoneType::Home:    return "home";
        case PhoneType::Service: return "service";
    }
    return "home";
}

bool phoneTypeFromString(const std::string& str, PhoneType& out) {
    if (str == "work" || str == "1") {
        out = PhoneType::Work;
        return true;
    }
    if (str == "home" || str == "2") {
        out = PhoneType::Home;
        return true;
    }
    if (str == "service" || str == "3") {
        out = PhoneType::Service;
        return true;
    }
    return false;
}
