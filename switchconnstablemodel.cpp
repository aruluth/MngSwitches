#include "switchconnstablemodel.h"

#include <QBrush>

SwitchConnsTableModel::SwitchConnsTableModel(
    DBComms::ModelPtr switchModel,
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
        return portStatuses[swID].value(port);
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




tmp::tmp(DBComms::ModelPtr swModel, DBComms *db, SwitchesListModel *swlist, QObject *parent)
    : ports(db->getSwitchModelPorts(swModel))
    , curModel(swModel)
    , conns(db->getSwitchConnectionsOfType(swModel))
    , portStatuses(db->getPortStatusesForModel(swModel))
    , QIdentityProxyModel(parent)
{
    setSourceModel(new filtering(swlist, curModel, this));
    // invalidate();
    // ports = db->getSwitchModelPorts(swModel);
    // switches = db->getSwitchesOfModel(swModel);
    // conns = db->getSwitchConnectionsOfType(swModel);
    // portStatuses = db->getPortStatusesForModel(swModel);
    // curModel = swModel;
}

int tmp::columnCount(const QModelIndex &parent) const
{
    return ports.length();
}

QVariant tmp::data(const QModelIndex &index, int role) const
{
    auto sourceind = mapToSource(index);
    auto sw = sourceind.data(Qt::UserRole).value<DBComms::SwitchPtr>();
    auto port = ports.at(index.column());
    if (role == Qt::DisplayRole &&
        conns.contains(sw->title) &&
        conns.at(sw->title).contains(port))
        return conns.at(sw->title).at(port);
    if (role == Qt::BackgroundRole) {
        auto status = getPortStatus(index);
        if (status & DBComms::Broken)
            return QColorConstants::Red;
        if (status & DBComms::Uplink)
            return QColorConstants::Green;
    }
    return {};
}

int tmp::getPortStatus(const QModelIndex &ind) const
{
    return 7;
}

void tmp::breakPort(const QModelIndex &)
{

}

void tmp::disconnectUser(const QModelIndex &)
{

}

void tmp::handleSwitchDoubleClicked(int)
{

}

filtering::filtering(QAbstractItemModel *md,
                     DBComms::ModelPtr curModel,
                     QObject *parent)
    : QSortFilterProxyModel(parent)
    , curModel(curModel)
{
    setSourceModel(md);
}


bool filtering::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
{
    auto sourceind = sourceModel()->index(source_row, 0, source_parent);
    auto sourcesw = sourceind.data(Qt::UserRole).value<DBComms::SwitchPtr>();
    return sourcesw->model == curModel;
}

QVariant tmp::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();
    if (orientation == Qt::Vertical)
        return sourceModel()->index(section, 0).data(Qt::DisplayRole);
    else
        return ports[section];
}

QModelIndex tmp::index(int row, int column, const QModelIndex &parent) const
{
    if (row < 0 || column < 0) return {};
    return createIndex(row, column, row*rowCount()+column);
}