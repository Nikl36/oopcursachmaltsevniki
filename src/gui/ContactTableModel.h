#pragma once

#include "../core/Contact.h"
#include <QAbstractTableModel>
#include <vector>

class ContactTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit ContactTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void setContacts(std::vector<Contact> contacts);
    const Contact* contactAt(int row) const;

private:
    std::vector<Contact> contacts_;
};
