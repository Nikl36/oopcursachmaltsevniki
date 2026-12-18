#include "src/cli/ConsoleApp.h"
#include "src/core/FileContactRepository.h"
#include "src/core/PhoneBookService.h"

#include <memory>

int main() {
    auto repo = std::make_shared<FileContactRepository>("contacts.db.txt");
    PhoneBookService service(repo);
    ConsoleApp app(service);
    app.run();
    return 0;
}
