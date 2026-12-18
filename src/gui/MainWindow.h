#pragma once

#include "../core/PhoneBookService.h"
#include "ContactTableModel.h"
#include <QLineEdit>
#include <QMainWindow>
#include <QSortFilterProxyModel>
#include <QTableView>
#include <memory>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(std::shared_ptr<PhoneBookService> service, const QString& storageLabel, QWidget* parent = nullptr);

private slots:
    void reloadData();
    void onAdd();
    void onEdit();
    void onDelete();
    void onFilterChanged(const QString& text);

private:
    std::shared_ptr<PhoneBookService> service_;
    ContactTableModel* model_;
    QSortFilterProxyModel* proxy_;
    QTableView* tableView_;
    QLineEdit* searchEdit_;

    int selectedContactId() const;
};
