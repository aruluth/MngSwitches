#ifndef SWITCHCONNSTABLEMODEL_H
#define SWITCHCONNSTABLEMODEL_H

#include "dbcomms.h"

#include <QAbstractTableModel>
#include <QObject>

class SwitchConnsTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit SwitchConnsTableModel(
        const DBComms::SwitchModel& switchModel,
        DBComms* db,
        QObject *parent = nullptr);

    int rowCount(const QModelIndex&) const override;
    int columnCount(const QModelIndex&) const override;

    QVariant data(
        const QModelIndex&,
        int role = Qt::DisplayRole) const override;
    QVariant headerData(
        int section,
        Qt::Orientation orientation,
        int role = Qt::DisplayRole) const override;
    

    void breakPort(const QModelIndex&);
    void disconnectUser(const QModelIndex&);
    int getPortStatus(const QModelIndex&) const;

public slots:
    void handleSwitchDoubleClicked(int);

signals:
    void switchDoubleClicked(DBComms::SwitchPtr);

private:
    QPair<QString, QString> getSwitchPort(const QModelIndex&) const;
    DBComms* db;
    QStringList ports;
    QList<DBComms::SwitchPtr> switches;
    std::map<QString, std::map<QString, int>> conns;
    QMap<QString, QMap<QString, int>> portStatuses;
};

#endif // SWITCHCONNSTABLEMODEL_H
