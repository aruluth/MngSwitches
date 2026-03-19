#ifndef DBCOMMS_H
#define DBCOMMS_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <map>
// #include <vector>

class DBComms : public QObject
{
    Q_OBJECT
public:
    struct User { // 1300
        QString surname;
        QString name;
        QString patronym;
        QString iin;
    };

    struct PhysAddress { // 500
        QString street;
        QString buildingID;
    };

    struct UserHW {
        QString description;
        QString mac;
        PhysAddress address;
        int apartNo;
    };

    struct SwitchModel {  // <10
        QString type;
        int capacity;
        QString brand;
        QString model;
        int id;
    };

    struct SwitchInfo { // 300
        QString model;
        int modelID;
        int capacity;
        int used;
        QString title;
        QString serial;
        QString ip;
        QString mac;
        QString description;
        PhysAddress address;

        bool operator<(const SwitchInfo& r) {
            return this->title < r.title;
        }
    };

    using SwitchPtr = std::shared_ptr<SwitchInfo>;

    enum PortStatusFlags {
        // Free = 1,
        Used = 1,
        Uplink = 2,
        Broken = 4
    };

    /*
     * free != used
     * broken != free, used
     * uplink != free
    */

    explicit DBComms(
        QString file = "./db.sqlite",
        QObject *parent = nullptr);
    ~DBComms() override;

    [[nodiscard]] QStringList getStreetList() const;
    [[nodiscard]] QStringList getBuildingsForStreet(const QString& street) const;
    // std::vector<SwitchPtr> getSwitchesAt(const PhysAddress& addr) const;


    // std::map<QString, int> getPortsForSwitch(QString sw);
    std::vector<std::pair<QString, int>> getPortsForSwitch(SwitchPtr sw);

    int addUser(const User&);
    bool addUserHw(const User&, const UserHW&);
    bool addUserHw(int uid, const UserHW&) const;
    bool addSwitchModel(const SwitchModel&);
    bool installSwitch(const SwitchModel&,
                       const PhysAddress&,
                       SwitchPtr);

    std::optional<User> findUserByIin(const QString& iin);
    std::optional<User> findUserByID(int);

    UserHW getUserHwOnSwitchPort(const QString&, const QString&) const;

    bool connectUserToComm(const QString& uhwMAC, const QString& swID, const QString& port);
    // const QString addrToString(const PhysAddress&);

    const std::vector<SwitchModel> &getSwitchTypes() const ;


    std::map<QString, std::map<QString, int>>
        getSwitchConnectionsOfType(const SwitchModel &model) const;

    QStringList getSwitchModelPorts(const SwitchModel &) const;
    QStringList getSwitchesOfModel(const SwitchModel &) const;
    QMap<QString, QMap<QString, int>> getPortStatusesForModel(const SwitchModel &model) const;

    QMap<QString, QPair<int, QString>> getMacAddrsInfo(const QList<QStringView> &) const;

    void breakPort(const QString& sw, const QString& port);
    void unbreakPort(const QString& sw, const QString& port);
    const std::vector<SwitchPtr>& getSwitches() const;
    QStringList getUplinkPorts(const SwitchModel &model) const;
    QStringList getUplinkPorts(SwitchPtr model) const;

    void disconnectFromSwitchPort(const QString&, const QString&);
    void addConnections(SwitchPtr, QVariantList ports, QVariantList macs, QVariantList descs);
    void dropConnectionsFromSwitch(SwitchPtr);

    std::tuple<
        std::vector<User>,
        std::vector<UserHW>,
        std::reference_wrapper<SwitchInfo>,
        QString>
    getUsersTable();


private:
    class UsersTableData {
    private:
        std::vector<User> users;
        std::vector<UserHW> userhws;
        std::map<QString,
                 SwitchPtr>
            switches;
        std::vector<QString> ports;
        DBComms* db;
        QStringList filters;
    public:
        UsersTableData(DBComms* db);

        UsersTableData& filterUser(const User&);
        UsersTableData& filterAddr(const PhysAddress&);
        UsersTableData& filterHw(const UserHW&);
        UsersTableData& filterSwitch(SwitchPtr);
    };

    void updateSwitches();
    void updateSModels();
    QSqlDatabase db;
    friend class UsersWidget;

    [[nodiscard]] QStringList queryList(const QString& q, QVariantList args) const;

    std::vector<SwitchPtr> switches;
    std::vector<SwitchModel> models;
    int addAddress(const PhysAddress&) const;

    template <typename T>
    std::optional<DBComms::User> findUserBy(QString field, T val) {
        QSqlQuery query;
        query.prepare("select * from Users where " + field + " == ?;");
        query.bindValue(0, val);
        query.exec();
        query.next();
        if (!query.isValid())
            return std::nullopt;
        ;
        return User {
            query.value("Surname").toString(),
            query.value("Name").toString(),
            query.value("Patronym").toString(),
            query.value("IIN").toString()
        };
    }
signals:
};

#endif // DBCOMMS_H
