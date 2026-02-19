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
    ~DBComms() override;

    [[nodiscard]] QStringList getStreetList() const;
    [[nodiscard]] QStringList getBuildingsForStreet(const QString& street) const;
    std::vector<SwitchInfo> getSwitchesAt(const PhysAddress& addr);


    std::map<QString, bool> getPortsForSwitch(const QString& sw);
    int addUser(const User&);
    bool addUserHw(const User&, const UserHW&);
    bool addUserHw(int uid, const UserHW&) const;
    bool addSwitchModel(const SwitchModel&);
    bool installSwitch(const SwitchModel&,
                       const PhysAddress&,
                       const SwitchInfo&);

    bool connectUserToComm(const QString& uhwMAC, const QString& swID, const QString& port);
    const QString addrToString(const PhysAddress&);

    QStringList getSwitchTypes() const;


    std::map<QString, std::map<QString, int>>
        getSwitchConnectionsOfType(const QString &model) const;

    QStringList getSwitchModelPorts(const QString &) const;
    QStringList getSwitchesOfModel(const QString &) const;

    QMap<QString, QPair<int, QString>> getMacAddrsInfo(const QList<QStringView> &) const;
private:
    void updateSwitches();
    QSqlDatabase db;

    [[nodiscard]] QStringList queryList(const QString& q, QVariantList args) const;

    std::vector<SwitchInfo> switches;
    std::vector<SwitchModel> models;
    int addAddress(const PhysAddress&) const;
signals:
};

#endif // DBCOMMS_H
