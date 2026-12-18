#include "Validator.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <regex>

namespace {
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return isLeapYear(year) ? 29 : 28;
        default:
            return 0;
    }
}

bool isBeforeToday(int year, int month, int day) {
    std::time_t now = std::time(nullptr);
    std::tm localTm{};
#if defined(_WIN32)
    localtime_s(&localTm, &now);
#else
    localtime_r(&now, &localTm);
#endif
    int curYear = localTm.tm_year + 1900;
    int curMonth = localTm.tm_mon + 1;
    int curDay = localTm.tm_mday;

    if (year != curYear) return year < curYear;
    if (month != curMonth) return month < curMonth;
    return day < curDay;
}

bool isLatinOrDigit(unsigned char c) {
    return std::isalnum(c) != 0;
}

bool isAsciiLetter(unsigned char c) {
    return std::isalpha(c) != 0;
}
} // namespace

std::string Validator::trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

std::string Validator::normalizeEmail(const std::string& email) {
    std::string cleaned = trim(email);
    cleaned.erase(
        std::remove_if(cleaned.begin(), cleaned.end(),
                       [](unsigned char c) { return std::isspace(c) != 0; }),
        cleaned.end());
    return cleaned;
}

bool Validator::isValidNamePart(const std::string& value, bool required) {
    std::string v = trim(value);
    if (v.empty()) {
        return !required;
    }
    if (v.front() == '-' || v.back() == '-') {
        return false;
    }

    // Проверка на UTF-8 кириллицу + ASCII-буквы/цифры/пробел/дефис
    bool hasFirstChar = false;
    for (size_t i = 0; i < v.size();) {
        unsigned char c = static_cast<unsigned char>(v[i]);
        if (c < 0x80) {
            if (!hasFirstChar && !isAsciiLetter(c)) {
                return false;
            }
            if (!isLatinOrDigit(c) && c != ' ' && c != '-') {
                return false;
            }
            hasFirstChar = true;
            ++i;
        } else if (i + 1 < v.size() && (c == 0xD0 || c == 0xD1)) {
            // Кириллица в UTF-8 (2 байта)
            hasFirstChar = true;
            i += 2;
        } else {
            return false;
        }
    }

    static const std::regex nonEmptyRe(R"(^.+$)");
    return std::regex_match(v, nonEmptyRe);
}

bool Validator::isValidPhone(const std::string& phone) {
    std::string p = trim(phone);
    static const std::regex re(
        R"(^(\+7|8)(\(\d{3}\)|\d{3})(\d{7}|\d{3}-\d{2}-\d{2})$)"
    );
    return std::regex_match(p, re);
}

bool Validator::isValidBirthDate(const std::string& date) {
    std::string d = trim(date);
    static const std::regex re(R"(^(\d{4})-(\d{2})-(\d{2})$)");
    std::smatch m;
    if (!std::regex_match(d, m, re)) {
        return false;
    }

    int year = std::stoi(m[1].str());
    int month = std::stoi(m[2].str());
    int day = std::stoi(m[3].str());

    if (month < 1 || month > 12) return false;
    int maxDay = daysInMonth(year, month);
    if (day < 1 || day > maxDay) return false;

    return isBeforeToday(year, month, day);
}

bool Validator::isValidEmail(const std::string& email) {
    std::string norm = normalizeEmail(email);
    static const std::regex re(R"(^[A-Za-z0-9]+(\.[A-Za-z0-9]+)*@[A-Za-z0-9]+(\.[A-Za-z0-9]+)+$)");
    return std::regex_match(norm, re);
}
