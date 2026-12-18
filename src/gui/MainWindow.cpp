#include "MainWindow.h"
#include "ContactDialog.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(std::shared_ptr<PhoneBookService> service,
                       const QString& storageLabel,
                       QWidget* parent)
    : QMainWindow(parent), service_(std::move(service)) {
    setWindowTitle(QString("Телефонный справочник — %1").arg(storageLabel));
    resize(920, 520);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    auto* topBar = new QHBoxLayout();
    searchEdit_ = new QLineEdit(this);
    searchEdit_->setPlaceholderText("Поиск по ФИО, email, адресу, дате или телефону...");
    topBar->addWidget(searchEdit_);

    auto* addBtn = new QPushButton("Добавить", this);
    auto* editBtn = new QPushButton("Редактировать", this);
    auto* delBtn = new QPushButton("Удалить", this);
    auto* refreshBtn = new QPushButton("Обновить", this);
    topBar->addWidget(addBtn);
    topBar->addWidget(editBtn);
    topBar->addWidget(delBtn);
    topBar->addWidget(refreshBtn);
    layout->addLayout(topBar);

    model_ = new ContactTableModel(this);
    proxy_ = new QSortFilterProxyModel(this);
    proxy_->setSourceModel(model_);
    proxy_->setFilterCaseSensitivity(Qt::CaseInsensitive);
    proxy_->setFilterKeyColumn(-1);

    tableView_ = new QTableView(this);
    tableView_->setModel(proxy_);
    tableView_->setSortingEnabled(true);
    tableView_->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView_->setSelectionMode(QAbstractItemView::SingleSelection);
    tableView_->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(tableView_);

    setCentralWidget(central);

    connect(searchEdit_, &QLineEdit::textChanged, this, &MainWindow::onFilterChanged);
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEdit);
    connect(delBtn, &QPushButton::clicked, this, &MainWindow::onDelete);
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::reloadData);

    reloadData();
}

void MainWindow::reloadData() {
    model_->setContacts(service_->listContacts());
}

int MainWindow::selectedContactId() const {
    QModelIndex idx = tableView_->currentIndex();
    if (!idx.isValid()) return -1;
    QModelIndex srcIdx = proxy_->mapToSource(idx);
    const Contact* c = model_->contactAt(srcIdx.row());
    return c ? c->id : -1;
}

void MainWindow::onFilterChanged(const QString& text) {
    proxy_->setFilterFixedString(text);
}

void MainWindow::onAdd() {
    ContactDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    std::string err;
    if (!service_->addContact(dlg.resultContact(), err)) {
        QMessageBox::warning(this, "Ошибка валидации", QString::fromStdString(err));
        return;
    }
    reloadData();
}

void MainWindow::onEdit() {
    int id = selectedContactId();
    if (id <= 0) {
        QMessageBox::information(this, "Выбор", "Выберите контакт в таблице.");
        return;
    }

    auto all = service_->listContacts();
    const Contact* target = nullptr;
    for (const auto& c : all) {
        if (c.id == id) {
            target = &c;
            break;
        }
    }
    if (!target) return;

    ContactDialog dlg(this, target);
    if (dlg.exec() != QDialog::Accepted) return;

    std::string err;
    if (!service_->editContact(dlg.resultContact(), err)) {
        QMessageBox::warning(this, "Ошибка валидации", QString::fromStdString(err));
        return;
    }
    reloadData();
}

void MainWindow::onDelete() {
    int id = selectedContactId();
    if (id <= 0) {
        QMessageBox::information(this, "Выбор", "Выберите контакт в таблице.");
        return;
    }
    if (service_->deleteContact(id)) {
        reloadData();
    }
}
