#include "swtchconnstablemodel.h"


SwtchConnsTableModel::SwtchConnsTableModel(
    int switchModelId,
    DBComms* db,
    QObject *parent)
    : QAbstractTableModel(parent)
{
    ports = db->getPortsForSwitch();
}

int SwtchConnsTableModel::rowCount(const QModelIndex & ind)
{

}

int SwtchConnsTableModel::columnCount(const QModelIndex & ind)
{

}

QVariant SwtchConnsTableModel::data(const QModelIndex & ind, int role)
{

}

QVariant SwtchConnsTableModel::headerData(int section, Qt::Orientation orientation, int role)
{

}
