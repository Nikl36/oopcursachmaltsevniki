#include "ContactTableModel.h"

#include <QStringList>

ContactTableModel::ContactTableModel(QObject* parent) : QAbstractTableModel(parent) {}

int ContactTableModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : static_cast<int>(contacts_.size());
}

int ContactTableModel::columnCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : 7;
}

QVariant ContactTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) return {};
    const auto& c = contacts_.at(static_cast<size_t>(index.row()));
    switch (index.column()) {
        case 0: return c.id;
        case 1: return QString::fromStdString(c.lastName);
        case 2: return QString::fromStdString(c.firstName);
        case 3: return QString::fromStdString(c.middleName);
        case 4: return QString::fromStdString(c.birthDate);
        case 5: return QString::fromStdString(c.email);
        case 6: {
            QStringList list;
            for (const auto& p : c.phones) {
                list << QString("[%1] %2")
                            .arg(QString::fromStdString(phoneTypeToString(p.type)))
                            .arg(QString::fromStdString(p.raw));
            }
            return list.join(", ");
        }
        default: return {};
    }
}

QVariant ContactTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) return {};
    switch (section) {
        case 0: return "ID";
        case 1: return "Фамилия";
        case 2: return "Имя";
        case 3: return "Отчество";
        case 4: return "Дата рождения";
        case 5: return "Email";
        case 6: return "Телефоны";
        default: return {};
    }
}

void ContactTableModel::setContacts(std::vector<Contact> contacts) {
    beginResetModel();
    contacts_ = std::move(contacts);
    endResetModel();
}

const Contact* ContactTableModel::contactAt(int row) const {
    if (row < 0 || row >= static_cast<int>(contacts_.size())) return nullptr;
    return &contacts_.at(static_cast<size_t>(row));
}
