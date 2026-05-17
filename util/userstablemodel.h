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
    
    void deleteUserAt(int row);
    void deleteUserHwAt(int row);
    void clear();
private:
    void filterUser(const DBComms::User&, QStringList&);
    void filterAddr(const DBComms::PhysAddress&, QStringList&);
    void filterHw(const DBComms::UserHW&, QStringList&);
    void filterSwitch(DBComms::SwitchPtr, QStringList&);

    DBComms* db;

    using UserPtr = std::shared_ptr<DBComms::User>;
    using UserHWPtr = std::shared_ptr<DBComms::UserHW>;
    using SwitchPtr = DBComms::SwitchPtr;

    struct TableRowData {
        UserPtr user;
        UserHWPtr userHW;
        SwitchPtr sw;
        QString port;
    };

    std::vector<UserPtr> users;
    std::vector<UserHWPtr> userhws;
    std::unordered_map<QString, SwitchPtr> switches;
    std::vector<TableRowData> tableData;
    void addFilter(const QString& field,
                   const QString& value,
                   bool fullMatch = false,
                   bool caseSensitive = true);
    QStringList filters, args;
    void addAddrFilter(const DBComms::PhysAddress &);
};

#endif // USERSTABLEMODEL_H
