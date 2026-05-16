#include "dbcomms.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDriver>
#include <QSqlField>
#include <vector>
#include <optional>

DBComms::DBComms(
    QString file,
    QObject *parent)
    : QObject{parent}
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(file);
    db.open();

    updateSModels();
    updateSwitches();
}

DBComms::~DBComms() {
    db.close();
}

QStringList DBComms::queryList(const QString& q, QVariantList args) const {
    QSqlQuery query(q, db);
    QStringList result;
    for (int i = 0; i < args.count(); ++i)
        query.bindValue(i, args[i]);
    query.exec();
    while (query.next())
        result << query.value(0).toString();
    return result;
}

int DBComms::addAddress(const PhysAddress & addr) const {
    QSqlQuery insStreet(db);
    insStreet.prepare("insert or ignore into Streets values (?);");
    insStreet.bindValue(0, addr.street);
    insStreet.exec();

    QSqlQuery insBuilding(db);
    insBuilding.prepare("insert or ignore into Buildings values (?, ?);");
    insBuilding.bindValue(0, addr.street);
    insBuilding.bindValue(1, addr.buildingID);
    insBuilding.exec();

    QSqlQuery selBId(db);
    selBId.prepare(
        "select rowid from Buildings"
        " where Street == ? and HouseNo == ?;");
    selBId.bindValue(0, addr.street);
    selBId.bindValue(1, addr.buildingID);
    selBId.exec();
    selBId.next();
    return selBId.value(0).toInt();
}

QStringList DBComms::getUplinkPorts(ModelPtr model) const {
    return queryList("select PortDesc from SwitchPorts "
                     "where ID == ? and IsUplink == 1;",
                     {model->id});
}

QStringList DBComms::getUplinkPorts(SwitchPtr sw) const {
    return queryList("select PortDesc from SwitchPorts "
                     "where ID == ? and IsUplink == 1;",
                     {sw->model->id});
}

void DBComms::disconnectFromSwitchPort(SwitchPtr sw, const QString &port)
{
    disconnectFromSwitchPort(sw->title, port);
    // QSqlQuery query(db);
    // query.prepare("delete from Connections where (SwitchMAC, Port) in "
    //               "(select SwitchMAC, PortRow from UsersAndConnsFullInfo "
    //               "where PortDesc == ? and Title == ?);");
    // query.bindValue(0, port);
    // query.bindValue(1, sw->title);
    // query.exec();
}

void DBComms::disconnectFromSwitchPort(const QString& sw, const QString &port)
{
    QSqlQuery query(db);
    query.prepare("delete from Connections where (SwitchMAC, Port) in "
                  "(select SwitchMAC, PortRow from UsersAndConnsFullInfo "
                  "where PortDesc == ? and Title == ?);");
    query.bindValue(0, port);
    query.bindValue(1, sw);
    query.exec();
}

void DBComms::removeUserHw(UserHW hw)
{
    QSqlQuery query(db);
    query.prepare("delete from UserHardware where MACaddr == ?;");
    query.bindValue(0, hw.mac);
    query.exec();
}

void DBComms::removeUser(User u)
{
    QSqlQuery query(db);
    query.prepare("delete from Users where IIN == ?;");
    query.bindValue(0, u.iin);
    query.exec();
}

QMap<QString, QString> DBComms::getDescriptions(SwitchPtr sw)
{
    QSqlQuery query(db);
    query.prepare("select PortDesc, Description "
                  "from AllSwitchesPorts "
                  "where MACaddr == ? "
                  "and UserID not null;");
    query.bindValue(0, sw->mac);
    query.exec();

    QMap<QString, QString> res;
    while (query.next())
        res[query.value("PortDesc").toString()] =
            query.value("Description").toString();

    return res;
}

QList<DBComms::SwitchPtr> DBComms::getAllSwitches()
{
    QList<SwitchPtr> result;
    QSqlQuery querySwitches(db);
    querySwitches.prepare("select * from InstalledSwitchesFullInfo;");
    querySwitches.exec();
    if (auto s = querySwitches.size(); s != -1)
        result.reserve(querySwitches.size());
    while (querySwitches.next()) {
        auto mod = models[querySwitches.value("ModelID").toInt()];
        result.push_back(
            std::make_shared<SwitchInfo>(
                mod,
                querySwitches.value("Used").toInt(),
                querySwitches.value("Title").toString(),
                querySwitches.value("SerialNo").toString(),
                querySwitches.value("IPaddr").toString(),
                querySwitches.value("MACaddr").toString(),
                querySwitches.value("Description").toString(),
                DBComms::PhysAddress(
                    querySwitches.value("Street").toString(),
                    querySwitches.value("HouseNo").toString()
                    )
                )
            );
    }
    return result;
}

void DBComms::addConnections(SwitchPtr sw, QVariantList ports, QVariantList macs, QVariantList descs)
{
    QSqlQuery query(db);
    query.prepare("with PortRows as "
                  "  (select sp.row, sp.PortDesc from SwitchPorts sp "
                  "   where ID == (select ID from InstalledSwitch where MACaddr == ?))"
                  "insert into Connections values ("
                  "?, "
                  "?, "
                  "(select row from PortRows where PortDesc == ?), "
                  "?);");
    QVariantList swmacs;
    for (int i = 0; i < ports.size(); i++)
        swmacs << sw->mac;
    query.addBindValue(swmacs);
    query.addBindValue(swmacs);
    query.addBindValue(macs);
    query.addBindValue(ports);
    query.addBindValue(descs);
    query.execBatch();
}

void DBComms::dropConnectionsFromSwitch(SwitchPtr sw)
{
    QSqlQuery query(db);
    query.prepare("delete from Connections "
                  "where SwitchMAC == ?;");
    query.bindValue(0, sw->mac);
    query.exec();
}

QStringList DBComms::getStreetList() const {
    return queryList("select * from Streets;", {});
}

QStringList DBComms::getBuildingsForStreet(const QString& street) const {
    return queryList("select HouseNo from Buildings where Street == ?;", {street});
}

void DBComms::updateSwitches() {
    // QSqlQuery queryModels(db);
    // queryModels.prepare(
    //     "select * from SwitchModel order by ID;");
    // queryModels.exec();
    // while (queryModels.next()) ;

    std::vector<SwitchPtr> result;
    QSqlQuery querySwitches(db);
    querySwitches.prepare("select * from InstalledSwitchesFullInfo;");
    querySwitches.exec();
    if (auto s = querySwitches.size(); s != -1)
        result.reserve(querySwitches.size());
    while (querySwitches.next()) {
        auto mod = models[querySwitches.value("ModelID").toInt()];
        result.push_back(
            std::make_shared<SwitchInfo>(
                mod,
                querySwitches.value("Used").toInt(),
                querySwitches.value("Title").toString(),
                querySwitches.value("SerialNo").toString(),
                querySwitches.value("IPaddr").toString(),
                querySwitches.value("MACaddr").toString(),
                querySwitches.value("Description").toString(),
                DBComms::PhysAddress(
                    querySwitches.value("Street").toString(),
                    querySwitches.value("HouseNo").toString()
                )
            )
        );
    }
    switches = std::move(result);
}

void DBComms::updateSModels()
{
    QSqlQuery maxIdQuery(db);
    maxIdQuery.prepare("select max(ID) as maxId from SwitchModel; ");
    maxIdQuery.exec();
    maxIdQuery.next();
    auto maxId = maxIdQuery.value("maxId").toInt();

    std::vector<ModelPtr> res(maxId + 1, std::make_shared<SwitchModel>());
    QSqlQuery queryModels(db);
    queryModels.prepare("select * from SwitchModel; ");
    queryModels.exec();
    while (queryModels.next()) {
        res[queryModels.value("ID").toInt()] =
            std::make_shared<SwitchModel>(
                queryModels.value("Type").toString(),
                queryModels.value("Capacity").toInt(),
                queryModels.value("Brand").toString(),
                queryModels.value("Model").toString(),
                queryModels.value("ID").toInt());
    }
    models = std::move(res);
}

const std::vector<DBComms::SwitchPtr>& DBComms::getSwitches() const {
    return switches;
}

std::vector<std::pair<QString, int>> DBComms::getPortsForSwitch(DBComms::SwitchPtr sw) {
    std::vector<std::pair<QString, int>> res;
    res.reserve(sw->model->capacity);
    QSqlQuery query;
    query.prepare(
        "select PortDesc, "
        "(case when UserHwMac is not null then 1 else 0 end) as isUsed, "
        "IsBroken, "
        "IsUplink "
        "from AllSwitchesPorts "
        "where Title == ? "
        "order by row; ");
    query.bindValue(0, sw->title);
    query.exec();

    while (query.next()) {
        auto port = query.value("PortDesc").toString();
        auto isUsed = query.value("IsUsed").toBool();
        auto isBroken = query.value("IsBroken").toBool();
        auto isUplink = query.value("IsUplink").toBool();
        int flags = 0;
        flags |= (isUsed * PortStatusFlags::Used)
                 |  (isBroken * PortStatusFlags::Broken)
                 |  (isUplink * PortStatusFlags::Uplink);
        res.emplace_back(port, flags);
    }
    return res;
}

int DBComms::addUser(const User& user) {
    QSqlQuery insertQuery(db);
    insertQuery.prepare(
        "insert or ignore into Users(Surname, Name, Patronym, IIN) values (?, ?, ?, ?);");
    insertQuery.bindValue(0, user.surname);
    insertQuery.bindValue(1, user.name);
    insertQuery.bindValue(2, user.patronym);
    insertQuery.bindValue(3, user.iin);
    insertQuery.exec();

    QSqlQuery isAddedAlready(db);
    isAddedAlready.prepare(
        "select ID from Users where IIN == ?;");
    isAddedAlready.bindValue(0, user.iin);
    isAddedAlready.exec();
    isAddedAlready.next();
    return isAddedAlready.value(0).toInt();
}

bool DBComms::addUserHw(const User& user, const UserHW& hw) {
    return addUserHw(addUser(user), hw);
}
bool DBComms::addUserHw(int uid, const UserHW& hw) const {
    QSqlQuery ins(db);
    ins.prepare("insert or replace into UserHardware "
                "(MACaddr, Description, User, InstallAddress, RoomNo) "
                "values (?, ?, ?, ?, ?);");
    ins.bindValue(0, hw.mac);
    ins.bindValue(1, hw.description);
    ins.bindValue(2, uid);
    int addrInd = addAddress(hw.address);
    ins.bindValue(3, addrInd);
    ins.bindValue(4, hw.apartNo);
    ins.exec();
    return ins.numRowsAffected() > 0;
}

bool DBComms::updateSwitch(SwitchPtr oldSw, SwitchPtr newSw)
{
    int addrId = addAddress(newSw->address);
    QSqlQuery query(db);
    query.prepare("update InstalledSwitch "
                  "  set Title = ?, "
                  "      IPaddr = ?, "
                  "      AddrIndex = ?, "
                  "      Description = ? "
                  "where MACaddr = ?;");
    query.bindValue(0, newSw->title);
    query.bindValue(1, newSw->ip);
    query.bindValue(2, addrId);
    query.bindValue(3, newSw->description);
    query.bindValue(4, newSw->mac);

    query.exec();
    return query.numRowsAffected() > 0;
}

bool DBComms::installSwitch(SwitchPtr sw)
{
    int addr = addAddress(sw->address);
    QSqlQuery query(db);
    query.prepare("insert into InstalledSwitch "
                  "(ID, Title, SerialNo, IPaddr, "
                  " MACaddr, AddrIndex, Description) "
                  "values (?, ?, ?, ?, ?, ?, ?);");
    query.bindValue(0, sw->model->id);
    query.bindValue(1, sw->title);
    query.bindValue(2, sw->serial);
    query.bindValue(3, sw->ip);
    query.bindValue(4, sw->mac);
    query.bindValue(5, addr);
    query.bindValue(6, sw->description);
    query.exec();
    if (query.numRowsAffected() > 0){
        switches.push_back(sw);
        return true;
    }
    return false;
}

DBComms::UserHW DBComms::getUserHwOnSwitchPort(const QString& sw, const QString& portDesc) const
{
    QSqlQuery query(db);
    query.prepare("select * from UserInfoAndHardware "
                  "where MACaddr in ( "
                  "  select UserHwMAC from AllSwitchesPorts "
                  "  where PortDesc == ? and Title == ?);");
    query.bindValue(0, portDesc);
    query.bindValue(1, sw);
    query.exec();
    query.next();
    return {
        query.value("Description").toString(),
        query.value("MACaddr").toString(),
        {
            query.value("AddrStreet").toString(),
            query.value("AddrBuilding").toString()
        },
        query.value("AddrApt").toInt()
    };
}

std::optional<DBComms::User> DBComms::findUserByID(int id)
{
    return findUserBy("ID", id);
}

std::optional<DBComms::User> DBComms::findUserByIin(const QString &iin)
{
    return findUserBy("IIN", iin);
}

bool DBComms::connectUserToComm(
    const QString &uhwMAC,
    const QString &swID,
    const QString &port)
{
    QSqlQuery createDesc(db);
    createDesc.prepare(
        "select concat('room ', h.RoomNo, ' ', u.Name, ' ', u.Surname) "
        "from UserHardware h join Users u on h.User == u.ID "
        "where h.MACaddr == ?;");
    createDesc.bindValue(0, uhwMAC);
    createDesc.exec();
    createDesc.next();

    QSqlQuery getSwMac(db);
    getSwMac.prepare(
        "select MACaddr from InstalledSwitch "
        "where Title == ?;");
    getSwMac.bindValue(0, swID);
    getSwMac.exec();
    getSwMac.next();

    QSqlQuery getPortRowid(db);
    getPortRowid.prepare(
        "select p.row from SwitchPorts p "
        "where p.PortDesc == ? and "
        "p.ID == (select ins.ID from InstalledSwitch ins "
        "   where ins.Title == ?);");
    getPortRowid.bindValue(0, port);
    getPortRowid.bindValue(1, swID);
    getPortRowid.exec();
    getPortRowid.next();

    const auto& swMAC = getSwMac.value(0);
    const auto& portRowid = getPortRowid.value(0);
    const auto& desc = createDesc.value(0);

    QSqlQuery ins(db);
    ins.prepare("insert or replace into Connections values "
                "(?, ?, ?, ?);");
    ins.bindValue(0, swMAC);
    ins.bindValue(1, uhwMAC);
    ins.bindValue(2, portRowid);
    ins.bindValue(3, desc);
    ins.exec();
    return ins.numRowsAffected() > 0;
}

const std::vector<DBComms::ModelPtr> &DBComms::getSwitchTypes() const {
    // std::set<QString> res;
    // for (const auto& s : switches)
    //     res.insert(s.model);
    return models;
}

std::map<QString, std::map<QString, int>> DBComms::getSwitchConnectionsOfType(
    ModelPtr model) const {

    QSqlQuery query(db);
    query.prepare(
        "select ins.Title, "
        "       uh.\"User\", "
        "       (select PortDesc from SwitchPorts "
        "        where row==c.Port) as Port "
        "from Connections c  "
        "   join UserHardware uh on c.UserHwMAC == uh.MACaddr  "
        "   join InstalledSwitch ins on c.SwitchMAC == ins.MACaddr "
        "where ins.ID == (select sm.ID from SwitchModel sm "
        "                 where sm.Type == ?); ");
    query.bindValue(0, model->type);
    query.exec();
    std::map<QString, std::map<QString, int>> res;
    while (query.next()) {
        auto port = query.value("Port").toString();
        auto user = query.value("User").toInt();
        auto sw = query.value("Title").toString();
        res[std::move(sw)][std::move(port)] = user;
    }
    return res;
}

QStringList DBComms::getSwitchModelPorts(ModelPtr model) const {
    return queryList(
        "select PortDesc from SwitchPorts "
        "where ID == ? "
        "order by row;",
        {model->id});
}

QList<DBComms::SwitchPtr> DBComms::getSwitchesOfModel(ModelPtr model) const {
    QList<DBComms::SwitchPtr> res;
    for (const auto& sw : switches)
        if (sw->model == model)
            res.append(sw);
    return res;
}

QMap<QString, QPair<int, QString>> DBComms::getMacAddrsInfo(const QList<QStringView> &maclist) const {
    QString queryText =
        "with macs as "
        "(select t.MACaddr, -1 as ID, t.Title as Name from InstalledSwitch t "
        "union all "
        "select uh.MACaddr, uh.\"User\", uh.Description "
        "from UserHardware uh join Users u on u.ID == uh.\"User\") "
        "select * from macs where MACaddr in (";
    for (int i = 0; i < maclist.count() - 1; i++)
        queryText = queryText % "?, ";
    queryText = maclist.count() ? queryText % "?" : queryText;
    queryText = queryText % ");";
    QSqlQuery query(db);
    query.prepare(queryText);
    for (int i = 0; i < maclist.count(); i++)
        query.bindValue(i, maclist.at(i).toString().toUpper());
    query.exec();

    QMap<QString, QPair<int, QString>> res;
    while (query.next())
        res[query.value(0).toString()] =
            {query.value(1).toInt(),
             query.value(2).toString()};
    return res;
}

QMap<QString, QMap<QString, int>> DBComms::getPortStatusesForModel(
    ModelPtr model) const
{
    QMap<QString, QMap<QString, int>> res;
    QSqlQuery query(db);
    query.prepare(
        "select Title, PortDesc, IsBroken, IsUplink "
        "from AllSwitchesPorts where ModelID == ?;");
    query.bindValue(0, model->id);
    query.exec();

    while (query.next()) {
        auto swTitle = query.value("Title").toString();
        auto port = query.value("PortDesc").toString();
        auto isBroken = query.value("IsBroken").toBool();
        auto isUplink = query.value("IsUplink").toBool();
        int flags = 0 | (isBroken * Broken) | (isUplink * Uplink);
        res[swTitle][port] = flags;
    }
    return res;
}

void DBComms::breakPort(const QString &sw, const QString &port)
{
    QSqlQuery query(db);
    query.prepare(
        "insert into BrokenPorts "
        "select asp.MACaddr, asp.row from AllSwitchesPorts asp "
        "where asp.Title == ? and asp.PortDesc == ?;");
    query.bindValue(0, sw);
    query.bindValue(1, port);
    query.exec();
}

void DBComms::unbreakPort(const QString& sw, const QString& port)
{
    QSqlQuery query(db);
    query.prepare(
        "with cur as "
        "   (select asp.row, asp.MACaddr "
        "    from AllSwitchesPorts asp "
        "    where asp.Title == ? "
        "      and asp.PortDesc == ?) "
        "delete from BrokenPorts "
        "where (Port, SwitchMAC) in cur; ");
    query.bindValue(0, sw);
    query.bindValue(1, port);
    query.exec();
}