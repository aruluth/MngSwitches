#include "switcheslistmodel.h"

SwitchesListModel::SwitchesListModel(DBComms *db, QObject *parent)
    : QAbstractListModel{parent}
    , db(db)
{
    switches = db->getAllSwitches();
}


int SwitchesListModel::rowCount(const QModelIndex &parent) const
{
    return switches.size();
}

QVariant SwitchesListModel::data(const QModelIndex &index, int role) const
{
    auto cur = switches[index.row()];
    if (cur && role == Qt::DisplayRole)
        return cur->title;
    if (cur && role == Qt::UserRole)
        return QVariant::fromValue(cur);
    if (cur && role == Qt::ToolTipRole)
        return tr("%1 (%2)\n"
                  "%3\n"
                  "Install location: %4 %5\n"
                  "MAC: %6\n"
                  "IP: %7\n"
                  "Ports: %8/%9 used.").arg(
                cur->title,
                cur->model->type,
                cur->description,
                cur->address.street,
                cur->address.buildingID,
                cur->mac,
                cur->ip).arg(
                cur->used).arg(
                cur->model->capacity);
    return {};
}

bool SwitchesListModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (role != Qt::UserRole)
        return false;
    auto cur = switches[index.row()];
    auto rep = value.value<DBComms::SwitchPtr>();
    if (db->updateSwitch(cur, rep)) {
        switches[index.row()] = rep;
        emit dataChanged(index, index, {role});
        return true;
    }
    return false;
}

bool SwitchesListModel::addRow(DBComms::SwitchPtr sw)
{
    if (db->installSwitch(sw)) {
        beginInsertRows({}, rowCount({}), rowCount({}));
        switches.push_back(sw);
        endInsertRows();
        return true;
    }
    return false;
}

// bool SwitchesListModel::insertRows(int row, int count, const QModelIndex &parent)
// {

// }

bool SwitchesListModel::removeRows(int row, int count, const QModelIndex &parent)
{
    // TODO
    return false;
}

Qt::ItemFlags SwitchesListModel::flags(const QModelIndex &index) const
{
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}