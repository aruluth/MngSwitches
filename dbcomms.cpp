#include "dbcomms.h"

#include <QSqlQuery>
#include <vector>
#include <ranges>

DBComms::DBComms(
    QString file,
    QObject *parent)
    : QObject{parent}
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(file);
    db.open();

    switches = updateSwitches();
}

DBComms::~DBComms() {
    db.close();
}

const QStringList DBComms::queryList(const QString& q) const {
    QSqlQuery query(q, db);
    QStringList result;
    query.exec();
    while (query.next())
        result << query.value(0).toString();
    return result;
}

const QStringList DBComms::getStreetList() const {
    return queryList("select * from Streets;");
}

const QStringList DBComms::getBuildingsForStreet(const QString& street) const {
    return queryList("select HouseNo from Buildings where Street == (" + street + ");");
}

const std::vector<DBComms::SwitchInfo> DBComms::updateSwitches() {
    std::vector<DBComms::SwitchInfo> result;
    QSqlQuery query(db);
    query.prepare("select * from InstalledSwitchesFullInfo;");
    query.exec();
    // result.reserve(query.size());
    while (query.next()) {
        result.emplace_back(
            query.value("Type").toString(),
            query.value("Capacity").toInt(),
            query.value("Used").toInt(),
            query.value("Title").toString(),
            query.value("SerialNo").toString(),
            query.value("IPaddr").toString(),
            query.value("MACaddr").toString(),
            query.value("Description").toString(),
            DBComms::PhysAddress(
                query.value("Street").toString(),
                query.value("HouseNo").toString()
            )
        );
    }
    return result;
}

std::vector<DBComms::SwitchInfo> DBComms::getSwitchesAt(const DBComms::PhysAddress& addr) {
    namespace views = std::ranges::views;
    auto res = switches | views::filter([&](const auto& a){return a.address.street == addr.street;});
    if (res.empty()) return switches;
    auto res2 = res | views::filter([&](const auto& a){return a.address.buildingID == addr.buildingID;});
    if (res2.empty()) return std::vector(res.begin(), res.end());
    return std::vector(res2.begin(), res2.end());
}
