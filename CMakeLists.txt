cmake_minimum_required(VERSION 3.16)
project(phonebook_cli LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(phonebook_cli
    main.cpp
    src/core/PhoneNumber.cpp
    src/core/Validator.cpp
    src/core/FileContactRepository.cpp
    src/core/PhoneBookService.cpp
    src/cli/ConsoleApp.cpp
)
