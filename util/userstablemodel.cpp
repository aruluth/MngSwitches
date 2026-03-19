#include "userstablemodel.h"

UsersTableModel::UsersTableModel(DBComms* db, QObject *parent)
    : QAbstractTableModel{parent}
    , db(db)
{}

int UsersTableModel::rowCount(const QModelIndex &) const
{
    return 0;
}

int UsersTableModel::columnCount(const QModelIndex & parent) const
{
    // iin - name(comb) - addr(comb) - umac - switch:port
    Q_UNUSED(parent);
    return 5;
}

QVariant UsersTableModel::data(const QModelIndex & ind, int role) const
{

}

QVariant UsersTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Vertical) return QVariant();
    if (role != Qt::DisplayRole) return QVariant();
    switch (section) {
    case 0: return tr("IIN");
    case 1: return tr("Name");
    case 2: return tr("Address");
    case 3: return tr("User's MAC");
    case 4: return tr("Switch");
    default: return QVariant();
    }
}

void UsersTableModel::updateFilters(const DBComms::User &, const DBComms::UserHW &, DBComms::SwitchPtr)
{

}

