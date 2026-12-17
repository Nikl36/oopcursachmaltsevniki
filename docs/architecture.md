# Архитектура проекта (Задача 0)

## Слои
1. **Core** (`src/core/`): `PhoneNumber`, `Contact`, `Validator`, `IContactRepository`, `FileContactRepository`, `PhoneBookService`.
2. **CLI** (`src/cli/`): `ConsoleApp` (Задача 1).
3. **DB** (`src/db/`): `PostgresContactRepository` — таблицы `contacts` и `contact_phones` (`ON DELETE CASCADE`, Задача 2).
4. **GUI** (`src/gui/`): `ContactTableModel`, `ContactDialog`, `MainWindow` (Задача 2).

## Валидация и нормализация
- **ФИО**: `trim`, старт с буквы, допустимы буквы/цифры/пробел/дефис, без дефиса в начале и конце.
- **Телефон**: `+78121234567`, `88121234567`, `+7(812)1234567`, `8(812)1234567`, `+7(812)123-45-67`, `8(812)123-45-67`.
- **Дата рождения**: валидная календарная дата с учётом месяцев и високосных годов, строго меньше текущей.
- **Email**: удаление пробелов и пробелов вокруг `@`, формат `<local>@<domain>` (латинские буквы и цифры).

## Выбор хранилища (Задача 2)
Конфигурационный файл (`config.ini`, в репо только `config.ini.example`), аргумент/переменная окружения или флаг в `CMakeLists.txt`.
