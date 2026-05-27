#ifndef SWITCHESLISTMODEL_H
#define SWITCHESLISTMODEL_H

#include <QAbstractListModel>
#include "../dbcomms.h"

class SwitchesListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    explicit SwitchesListModel(
        DBComms* db,
        QObject *parent = nullptr);

private:
    DBComms* db;
    QList<DBComms::SwitchPtr> switches;
    QMap<DBComms::SwitchPtr, QModelIndex> indexes;

    // QAbstractItemModel interface
public:
    int rowCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    // bool insertRows(int row, int count, const QModelIndex &parent) override;
    bool addRow(DBComms::SwitchPtr sw);
    bool removeRows(int row, int count, const QModelIndex &parent) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

public slots:
    bool userConnected(DBComms::SwitchPtr sw);
};

#endif // SWITCHESLISTMODEL_H
