#ifndef DBCOMMS_H
#define DBCOMMS_H

#include <QObject>
#include <QSqlDatabase>
// #include <vector>

class DBComms : public QObject
{
    Q_OBJECT
public:
    struct User {
        QString name;
        QString iin;
    };

    struct PhysAddress {
        QString street;
        QString buildingID;
    };

    struct UserHW {
        QString description;
        QString mac;
        PhysAddress address;
        int apartNo;
    };

    struct SwitchModel {
        QString type;
        int capacity;
        QString brand;
        QString model;
        int id;
    };

    struct SwitchInfo {
        QString type;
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


    const std::vector<std::pair<QString, bool>>
        getPortsForSwitch(const QString& sw);
    int addUserAndHW(const User&, const UserHW&);
    bool addSwitchModel(const SwitchModel&);
    bool installSwitch(const SwitchModel&,
                       const PhysAddress&,
                       const SwitchInfo&);

    bool connectUserToComm(int UID, const QString& swID, const QString& port);
    const QString addrToString(const PhysAddress&);

private:
    const std::vector<DBComms::SwitchInfo> updateSwitches();
    QSqlDatabase db;
    const QStringList queryList(const QString& q) const;
    std::vector<SwitchInfo> switches;
signals:
};

#endif // DBCOMMS_H
