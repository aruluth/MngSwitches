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
    // del - iin - name(comb) - addr(comb) - umac - switch:port
    Q_UNUSED(parent);
    return 6;
}

QVariant UsersTableModel::data(const QModelIndex & ind, int role) const
{

}

QVariant UsersTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Vertical) return QVariant();
    if (role != Qt::DisplayRole) return QVariant();
    switch (section) {
    case 0: return "";
    case 1: return tr("IIN");
    case 2: return tr("Name");
    case 3: return tr("Address");
    case 4: return tr("User's MAC");
    case 5: return tr("Switch");
    default: return QVariant();
    }
}

