#ifndef DBCOMMS_H
#define DBCOMMS_H

#include <QObject>
#include <QSqlDatabase>
#include <map>
// #include <vector>

class DBComms : public QObject
{
    Q_OBJECT
public:
    struct User { // ~1300
        QString surname;
        QString name;
        QString patronym;
        QString iin;
    };

    struct PhysAddress { // ~500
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

    struct SwitchInfo { // ~300
        QString model;
        int capacity;
        int used;
        QString title;
        QString serial;
        QString ip;
        QString mac;
        QString description;
        PhysAddress address;
    };

    explicit DBComms(
        QString file = "./db.sqlite",
        QObject *parent = nullptr);
    ~DBComms();

    const QStringList getStreetList() const;
    const QStringList getBuildingsForStreet(const QString& street) const;
    std::vector<SwitchInfo> getSwitchesAt(const PhysAddress& addr);


    std::map<QString, bool> getPortsForSwitch(const QString& sw);
    int addUser(const User&);
    bool addUserHw(const User&, const UserHW&);
    bool addUserHw(int uid, const UserHW&);
    bool addSwitchModel(const SwitchModel&);
    bool installSwitch(const SwitchModel&,
                       const PhysAddress&,
                       const SwitchInfo&);

    bool connectUserToComm(const QString& uhwMAC, const QString& swID, const QString& port);
    const QString addrToString(const PhysAddress&);

    QStringList getSwitchTypes();


    std::map<QString, std::map<QString, int>>
        getSwitchConnectionsOfType(const QString &model);

    QStringList getSwitchModelPorts(const QString &);
    QStringList getSwitchesOfModel(const QString &);
private:
    void updateSwitches();
    QSqlDatabase db;
    const QStringList queryList(const QString& q) const;
    std::vector<SwitchInfo> switches;
    std::vector<SwitchModel> models;
    int addAddress(const PhysAddress&);
signals:
};

#endif // DBCOMMS_H
