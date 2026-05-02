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
    portStatuses = db->getPortStatusesForModel(switchModel);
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
    auto [sw, port] = getSwitchPort(ind);
    if (role == Qt::DisplayRole &&
        conns.contains(sw) &&
        conns.at(sw).contains(port))
        return conns.at(sw).at(port);
    if (role == Qt::BackgroundRole) {
        auto status = getPortStatus(ind);
        if (status & DBComms::PortStatusFlags::Broken)
            return QColorConstants::Red;
        if (status & DBComms::PortStatusFlags::Uplink)
            return QColorConstants::Green;
    }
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
        return switches[section]->title;
    else
        return ports[section];
}

void SwitchConnsTableModel::breakPort(const QModelIndex & ind)
{
    auto [swID, port] = getSwitchPort(ind);
    if (portStatuses.contains(swID)
        && portStatuses[swID].contains(port)) {
        db->unbreakPort(swID, port);
    }
    else {
        db->breakPort(swID, port);
    }
    portStatuses[swID][port] ^= DBComms::PortStatusFlags::Broken;
}

void SwitchConnsTableModel::disconnectUser(const QModelIndex &ind)
{
    auto [swID, port] = getSwitchPort(ind);
    conns.at(swID).erase(port);
    db->disconnectFromSwitchPort(swID, port);
}

int SwitchConnsTableModel::getPortStatus(const QModelIndex& ind) const
{
    auto [swID, port] = getSwitchPort(ind);
    if (portStatuses.contains(swID) &&
        portStatuses[swID].contains(port))
        return portStatuses[swID][port];
    return 0;
}

void SwitchConnsTableModel::handleSwitchDoubleClicked(int ind)
{
    emit switchDoubleClicked(switches.at(ind));
}

QPair<QString, QString> SwitchConnsTableModel::getSwitchPort(const QModelIndex & ind) const
{
    auto port = headerData(ind.column(), Qt::Horizontal).toString();
    auto swID = headerData(ind.row(), Qt::Vertical).toString();
    return {swID, port};
}
