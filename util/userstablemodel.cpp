#include "userstablemodel.h"

UsersTableModel::UsersTableModel(DBComms* db, QObject *parent)
    : QAbstractTableModel{parent}
    , db(db)
{
    for (const auto& s : db->getSwitches())
        switches[s->title] = s;
    updateFilters({}, {}, {});
}

int UsersTableModel::rowCount(const QModelIndex &) const
{
    return tableData.size();
}

int UsersTableModel::columnCount(const QModelIndex & parent) const
{
    // iin - name(comb) - addr(comb) - umac - switch:port
    Q_UNUSED(parent);
    return 5;
}

QVariant UsersTableModel::data(const QModelIndex & ind, int role) const
{
    auto row = ind.row(), col = ind.column();
    if (role != Qt::DisplayRole) return {};

    auto [u, hw, sw, port] = tableData[row];

    switch (col) {
    case 0: return tableData[row].user->iin;

    case 1: {
        return
            QString("%1 %2 %3")
                .arg(u->surname,
                     u->name,
                     u->patronym);
    }
    case 2: {
        if (hw)
            return tr("%1 %2, room %3")
                   .arg(hw->address.street,
                        hw->address.buildingID)
                   .arg(hw->apartNo);
        break;
    }
    case 3: {
        if (hw)
            return hw->mac;
        break;
    }

    case 4:
        if (sw)
            return sw->title;
    }
    return {};
}

QVariant UsersTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Vertical) return QVariant();
    if (role != Qt::DisplayRole) return QVariant();
    switch (section) {
    case 0: return tr("IIN");
    case 1: return tr("Name");
    case 2: return tr("Address");
    case 3: return tr("User's MAC");
    case 4: return tr("Switch");
    default: return QVariant();
    }
}

void UsersTableModel::updateFilters(const DBComms::User& user,
                                    const DBComms::UserHW& uhw,
                                    DBComms::SwitchPtr sw)
{
    beginResetModel();
    filters.clear();
    args.clear();
    tableData.clear();
    users.clear();
    userhws.clear();
    addFilter("IIN", user.iin, false, true);
    addFilter("Name", user.name, false);
    addFilter("Surname", user.surname, false);
    addFilter("Patronym", user.patronym, false);
    addFilter("UserMAC", uhw.mac);
    addAddrFilter(uhw.address);
    // addAddrFilters(filters, sw->address, uhw.address);
    if (sw)
        addFilter("Title", sw->title, true);

    QSqlQuery query(db->db);
    if (filters.empty())
        query.prepare("select * from UsersAndConnsFullInfo limit 10;");
    else {
        QString tmp("select * from UsersAndConnsFullInfo where ");
        tmp += filters.join(" and ");
        tmp += " limit 10;";
        query.prepare(tmp);
    }
    for (int i = 0; i < args.size(); i++)
        query.bindValue(i, args[i]);

    query.exec();

    while (query.next()) {
        auto u = std::make_shared<DBComms::User>(
            query.value("Surname").toString(),
            query.value("Name").toString(),
            query.value("Patronym").toString(),
            query.value("IIN").toString()
        );
        UserHWPtr hw = std::make_shared<DBComms::UserHW>(
            "",
            query.value("UserMAC").toString(),
            DBComms::PhysAddress {
                query.value("UHStreet").toString(),
                query.value("UHHouse").toString()
            },
            query.value("UHRoom").toInt()
        );
        auto sw = query.value("Title").toString();
        auto curSw = switches[sw];
        auto port = query.value("PortDesc").toString();

        users.push_back(u);
        userhws.push_back(hw);

        tableData.emplace_back(u, hw, curSw, port);
    }
    endResetModel();
}

void UsersTableModel::deleteUserAt(int row)
{
    auto& [u, hw, sw, port] = tableData[row];
    if (sw)
        db->disconnectFromSwitchPort(sw, port);
    if (hw)
        db->removeUserHw(*hw.get());
    if (u)
        db->removeUser(*u.get());
    removeRow(row);
    tableData.erase(std::next(tableData.begin(), row));
}

void UsersTableModel::deleteUserHwAt(int row)
{
    auto& [u, hw, sw, port] = tableData[row];
    if (sw)
        db->disconnectFromSwitchPort(sw, port);
    if (hw)
        db->removeUserHw(*hw.get());
    tableData[row].userHW.reset();
    emit dataChanged(createIndex(row, 0),
                     createIndex(row, 4));
}

void UsersTableModel::addFilter(
    const QString& field,
    const QString& value,
    bool fullMatch,
    bool caseSensitive)
{
    if (!value.size()) return;
    //if (filters.size()) filters << " and ";
    auto lhs = QString(caseSensitive ? "%1" : "upper(%1)")
                   .arg(field);
    auto rhs = QString(fullMatch ? "%1" : "%%1%")
                   .arg(value);
    auto f = QString("%1 like ?").arg(lhs);
    filters << f;
    args << rhs;
}

void UsersTableModel::addAddrFilter(const DBComms::PhysAddress& addr)
{
    if (!addr.street.isEmpty()) {
        filters << "(UHStreet like ? or SwitchStreet like ?)";
        args << addr.street << addr.street;
    }
    if (!addr.buildingID.isEmpty()) {
        filters << "(UHHouse like ? or SwitchHouse like ?)";
        args << addr.buildingID << addr.buildingID;
    }
}

void UsersTableModel::clear() {
    updateFilters({}, {}, {});
}