#pragma once

#include "IContactRepository.h"
#include <string>

class FileContactRepository : public IContactRepository {
public:
    explicit FileContactRepository(std::string filePath);

    std::vector<Contact> loadAll() override;
    Contact add(const Contact& contact) override;
    bool update(const Contact& contact) override;
    bool remove(int id) override;
    std::optional<Contact> findById(int id) override;

private:
    std::string filePath_;

    void saveAll(const std::vector<Contact>& contacts);
    static std::string escape(const std::string& s);
    static std::string unescape(const std::string& s);
};
