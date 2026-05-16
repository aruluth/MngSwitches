#ifndef SWITCHMODELLISTMODEL_H
#define SWITCHMODELLISTMODEL_H

#include <QAbstractItemModel>
// #include <QObject>
#include "../dbcomms.h"

class SwitchModelListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    explicit SwitchModelListModel(DBComms* db, QObject *parent = nullptr);


    // QAbstractItemModel interface
public:
    int rowCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;

private:
    DBComms* db;
    std::vector<DBComms::ModelPtr> types;
};

#endif // SWITCHMODELLISTMODEL_H
