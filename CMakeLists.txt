cmake_minimum_required(VERSION 3.16)
project(phonebook_qt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql)

add_executable(phonebook_qt
    main.cpp
    src/core/PhoneNumber.cpp
    src/core/Validator.cpp
    src/core/FileContactRepository.cpp
    src/core/PhoneBookService.cpp
    src/cli/ConsoleApp.cpp
    src/db/PostgresContactRepository.cpp
    src/gui/ContactTableModel.cpp
    src/gui/ContactDialog.cpp
    src/gui/MainWindow.cpp
)

target_link_libraries(phonebook_qt PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Sql)
