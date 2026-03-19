#ifndef USERSTABLEMODEL_H
#define USERSTABLEMODEL_H

#include <QAbstractTableModel>
#include "../dbcomms.h"

class UsersTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit UsersTableModel(DBComms* db, QObject* parent);
    int rowCount(const QModelIndex&) const override;
    int columnCount(const QModelIndex&) const override;
    QVariant data(
        const QModelIndex&,
        int role=Qt::DisplayRole) const override;
    QVariant headerData(
        int section,
        Qt::Orientation orientation,
        int role = Qt::DisplayRole) const override;

    void updateFilters(const DBComms::User&,
                       const DBComms::UserHW&,
                       DBComms::SwitchPtr);
private:
    DBComms* db;
    // DBComms::UsersTableData dbData;
};

#endif // USERSTABLEMODEL_H
