# Телефонный справочник (C++17 / Qt / PostgreSQL)

Курсовой проект по ООП: телефонный справочник с модульной архитектурой, строгой регулярной валидацией полей, поддержкой GUI (Qt) и CLI, а также двумя взаимозаменяемыми хранилищами через интерфейс `IContactRepository` — текстовый файл и PostgreSQL.

## Архитектура и ветки

- `task-0-architecture` — проектирование классов, схема данных и отчёт.
- `task-1-cli-file-storage` — ядро (`Contact`, `PhoneNumber`, `Validator`, `PhoneBookService`), `FileContactRepository` и консольный режим.
- `task-2-qt-postgres` — графический интерфейс на Qt (`MainWindow`, `ContactTableModel`, `ContactDialog`), `PostgresContactRepository` (`QPSQL`), выбор хранилища через `config.ini` и флаги запуска с сохранением файлового бэкенда.

## Структура проекта

- `main.cpp` — разбор флагов (`--storage=file|pg`, `--cli`), чтение `config.ini` и запуск GUI/CLI.
- `CMakeLists.txt` — сборка `phonebook_qt` с `Qt6`/`Qt5` (`Widgets`, `Sql`).
- `config.ini.example` — шаблон конфигурации (локальный `config.ini` с паролями и `build-qt/` в репозитории не хранятся).
- `src/core/` — доменная модель, регулярная валидация, бизнес-логика и `FileContactRepository`.
- `src/cli/` — консольный интерфейс (`ConsoleApp`).
- `src/db/` — `PostgresContactRepository` (таблицы `contacts` и `contact_phones` с `ON DELETE CASCADE`).
- `src/gui/` — табличная модель, `QSortFilterProxyModel` (поиск и сортировка), диалог редактирования с `QDateEdit` и главное окно.

## Зависимости

- Компилятор с поддержкой C++17 и `cmake` (3.16+)
- Qt (`Widgets`, `Sql`) и драйвер `QPSQL`
- PostgreSQL (для режима `pg`)

## Сборка

```bash
cmake -B build-qt -DCMAKE_BUILD_TYPE=Debug
cmake --build build-qt -j
```

## Настройка и запуск

```bash
cp config.ini.example config.ini

# GUI + файловое хранилище
./build-qt/phonebook_qt --storage=file

# GUI + PostgreSQL
./build-qt/phonebook_qt --storage=pg

# Консольный режим поверх файлового хранилища
./build-qt/phonebook_qt --storage=file --cli
```

## Схема PostgreSQL

Таблицы создаются автоматически при первом успешном подключении `PostgresContactRepository::connect()`:

```sql
CREATE TABLE IF NOT EXISTS contacts (
    id SERIAL PRIMARY KEY,
    last_name TEXT NOT NULL,
    first_name TEXT NOT NULL,
    middle_name TEXT NOT NULL DEFAULT '',
    address TEXT NOT NULL,
    birth_date TEXT NOT NULL,
    email TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS contact_phones (
    id SERIAL PRIMARY KEY,
    contact_id INTEGER NOT NULL REFERENCES contacts(id) ON DELETE CASCADE,
    phone_type TEXT NOT NULL,
    phone_raw TEXT NOT NULL
);
```
