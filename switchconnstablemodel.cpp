#include "switchconnstablemodel.h"

#include <QBrush>

SwitchConnsTableModel::SwitchConnsTableModel(
    const DBComms::SwitchModel& switchModel,
    DBComms* db,
    QObject *parent)
    : QAbstractTableModel(parent), db(db)
{
    ports = db->getSwitchModelPorts(switchModel);
    switches = db->getSwitchesOfModel(switchModel);
    conns = db->getSwitchConnectionsOfType(switchModel);
    broken = db->getBrokenPorts(switchModel);
}

int SwitchConnsTableModel::rowCount(const QModelIndex & ind) const
{
    return switches.length();
}

int SwitchConnsTableModel::columnCount(const QModelIndex & ind) const
{
    return ports.length();
}

QVariant SwitchConnsTableModel::data(
    const QModelIndex & ind,
    int role) const
{
    const auto& port = ports[ind.column()];
    const auto& sw = switches[ind.row()];
    if (role == Qt::DisplayRole &&
        conns.contains(sw) &&
        conns.at(sw).contains(port))
        return conns.at(sw).at(port);
    if (role == Qt::BackgroundRole &&
        broken.contains(sw) &&
        broken[sw].contains(port))
        return QColorConstants::Red;
    return {};
}

QVariant SwitchConnsTableModel::headerData(
    int section,
    Qt::Orientation orientation,
    int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();
    if (orientation == Qt::Vertical)
        return switches[section];
    else
        return ports[section];
}

void SwitchConnsTableModel::breakPort(const QModelIndex & ind)
{
    auto port = headerData(ind.column(), Qt::Horizontal).toString();
    auto swID = headerData(ind.row(), Qt::Vertical).toString();
    if (broken.contains(swID) && broken[swID].contains(port)) {
        db->unbreakPort(swID, port);
        broken[swID].remove(port);
    }
    else {
        db->breakPort(swID, port);
        broken[swID].insert(port);
    }
}

void SwitchConnsTableModel::disconnectUser(const QModelIndex &ind)
{
    auto port = headerData(ind.column(), Qt::Horizontal).toString();
    auto swID = headerData(ind.row(), Qt::Vertical).toString();
    conns.at(swID).erase(port);
    db->disconnectFromSwitchPort(swID, port);
}
