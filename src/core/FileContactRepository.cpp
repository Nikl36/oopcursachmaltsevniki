#include "FileContactRepository.h"

#include <algorithm>
#include <fstream>
#include <sstream>

FileContactRepository::FileContactRepository(std::string filePath)
    : filePath_(std::move(filePath)) {}

std::string FileContactRepository::escape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '|') out += "\\p";
        else if (c == ';') out += "\\s";
        else if (c == ':') out += "\\c";
        else if (c == '\n') out += "\\n";
        else out += c;
    }
    return out;
}

std::string FileContactRepository::unescape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char n = s[i + 1];
            if (n == '\\') out += '\\';
            else if (n == 'p') out += '|';
            else if (n == 's') out += ';';
            else if (n == 'c') out += ':';
            else if (n == 'n') out += '\n';
            else out += n;
            ++i;
        } else {
            out += s[i];
        }
    }
    return out;
}

std::vector<Contact> FileContactRepository::loadAll() {
    std::vector<Contact> contacts;
    std::ifstream in(filePath_);
    if (!in.is_open()) {
        return contacts;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::vector<std::string> fields;
        std::stringstream ss(line);
        std::string item;
        while (std::getline(ss, item, '|')) {
            fields.push_back(item);
        }
        if (fields.size() < 7) continue;

        Contact c;
        c.id = std::stoi(fields[0]);
        c.lastName = unescape(fields[1]);
        c.firstName = unescape(fields[2]);
        c.middleName = unescape(fields[3]);
        c.address = unescape(fields[4]);
        c.birthDate = unescape(fields[5]);
        c.email = unescape(fields[6]);

        if (fields.size() >= 8 && !fields[7].empty()) {
            std::stringstream pss(fields[7]);
            std::string pitem;
            while (std::getline(pss, pitem, ';')) {
                auto colon = pitem.find(':');
                if (colon == std::string::npos) continue;
                PhoneType type;
                if (!phoneTypeFromString(pitem.substr(0, colon), type)) continue;
                c.phones.push_back(PhoneNumber{type, unescape(pitem.substr(colon + 1))});
            }
        }
        contacts.push_back(std::move(c));
    }
    return contacts;
}

void FileContactRepository::saveAll(const std::vector<Contact>& contacts) {
    std::ofstream out(filePath_, std::ios::trunc);
    for (const auto& c : contacts) {
        out << c.id << '|'
            << escape(c.lastName) << '|'
            << escape(c.firstName) << '|'
            << escape(c.middleName) << '|'
            << escape(c.address) << '|'
            << escape(c.birthDate) << '|'
            << escape(c.email) << '|';

        for (size_t i = 0; i < c.phones.size(); ++i) {
            if (i > 0) out << ';';
            out << phoneTypeToString(c.phones[i].type) << ':' << escape(c.phones[i].raw);
        }
        out << '\n';
    }
}

Contact FileContactRepository::add(const Contact& contact) {
    auto contacts = loadAll();
    int maxId = 0;
    for (const auto& c : contacts) {
        if (c.id > maxId) maxId = c.id;
    }
    Contact created = contact;
    created.id = maxId + 1;
    contacts.push_back(created);
    saveAll(contacts);
    return created;
}

bool FileContactRepository::update(const Contact& contact) {
    auto contacts = loadAll();
    for (auto& c : contacts) {
        if (c.id == contact.id) {
            c = contact;
            saveAll(contacts);
            return true;
        }
    }
    return false;
}

bool FileContactRepository::remove(int id) {
    auto contacts = loadAll();
    auto it = std::remove_if(contacts.begin(), contacts.end(),
                             [id](const Contact& c) { return c.id == id; });
    if (it == contacts.end()) return false;
    contacts.erase(it, contacts.end());
    saveAll(contacts);
    return true;
}

std::optional<Contact> FileContactRepository::findById(int id) {
    auto contacts = loadAll();
    for (const auto& c : contacts) {
        if (c.id == id) return c;
    }
    return std::nullopt;
}
