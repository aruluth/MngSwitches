#ifndef SWTCHCONNSTABLEMODEL_H
#define SWTCHCONNSTABLEMODEL_H

#include "dbcomms.h"

#include <QAbstractTableModel>
#include <QObject>

class SwtchConnsTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit SwtchConnsTableModel(
        int switchModelId,
        DBComms* db,
        QObject *parent = nullptr);

    int rowCount(const QModelIndex&);
    int columnCount(const QModelIndex&);

    QVariant data(
        const QModelIndex&,
        int role = Qt::DisplayRole);
    QVariant headerData(
        int section,
        Qt::Orientation orientation,
        int role = Qt::DisplayRole);

private:
    DBComms* db;
};

#endif // SWTCHCONNSTABLEMODEL_H
