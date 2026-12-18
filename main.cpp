#include "src/cli/ConsoleApp.h"
#include "src/core/FileContactRepository.h"
#include "src/core/PhoneBookService.h"
#include "src/db/PostgresContactRepository.h"
#include "src/gui/MainWindow.h"

#include <QApplication>
#include <QMessageBox>
#include <QSettings>
#include <QString>
#include <memory>

int main(int argc, char* argv[]) {
    bool useCli = false;
    QString storageOverride;

    for (int i = 1; i < argc; ++i) {
        QString arg = QString::fromLocal8Bit(argv[i]);
        if (arg == "--cli") {
            useCli = true;
        } else if (arg.startsWith("--storage=")) {
            storageOverride = arg.mid(QString("--storage=").size());
        }
    }

    QSettings settings("config.ini", QSettings::IniFormat);
    QString storageType = storageOverride.isEmpty()
                              ? settings.value("storage/type", "file").toString()
                              : storageOverride;

    std::shared_ptr<IContactRepository> repo;
    QString label;

    if (storageType == "pg" || storageType == "postgres") {
        PostgresConfig cfg;
        cfg.host = settings.value("postgres/host", "127.0.0.1").toString();
        cfg.port = settings.value("postgres/port", 5432).toInt();
        cfg.dbName = settings.value("postgres/dbname", "phonebook").toString();
        cfg.user = settings.value("postgres/user", "postgres").toString();
        cfg.password = settings.value("postgres/password", "").toString();

        auto pgRepo = std::make_shared<PostgresContactRepository>(cfg);
        if (!useCli) {
            QApplication app(argc, argv);
            QString err;
            if (!pgRepo->connect(err)) {
                QMessageBox::critical(nullptr, "PostgreSQL", "Не удалось подключиться к БД: " + err);
                return 1;
            }
            auto service = std::make_shared<PhoneBookService>(pgRepo);
            MainWindow w(service, "PostgreSQL");
            w.show();
            return app.exec();
        }
        QString err;
        if (!pgRepo->connect(err)) {
            return 1;
        }
        repo = pgRepo;
        label = "PostgreSQL";
    } else {
        QString filePath = settings.value("storage/file_path", "contacts.db.txt").toString();
        repo = std::make_shared<FileContactRepository>(filePath.toStdString());
        label = "Файл (" + filePath + ")";
    }

    if (useCli) {
        PhoneBookService service(repo);
        ConsoleApp app(service);
        app.run();
        return 0;
    }

    QApplication app(argc, argv);
    auto service = std::make_shared<PhoneBookService>(repo);
    MainWindow w(service, label);
    w.show();
    return app.exec();
}
