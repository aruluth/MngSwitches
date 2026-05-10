#ifndef SWITCHCONNSTABLEMODEL_H
#define SWITCHCONNSTABLEMODEL_H

#include "dbcomms.h"
#include "util/switcheslistmodel.h"

#include <QAbstractTableModel>
#include <QIdentityProxyModel>
#include <QObject>
#include <QSortFilterProxyModel>

class SwitchConnsTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit SwitchConnsTableModel(
        DBComms::ModelPtr switchModel,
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

class tmp : public QIdentityProxyModel {
    Q_OBJECT
public:
    tmp(DBComms::ModelPtr swModel,
        DBComms* db,
        SwitchesListModel* sws,
        QObject* parent);

    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    int getPortStatus(const QModelIndex& ind) const;

    void breakPort(const QModelIndex&);
    void disconnectUser(const QModelIndex&);

public slots:
    void handleSwitchDoubleClicked(int);

signals:
    void switchDoubleClicked(DBComms::SwitchPtr);

private:
    DBComms::ModelPtr curModel;
    QStringList ports;
    std::map<QString, std::map<QString, int>> conns;
    QMap<QString, QMap<QString, int>> portStatuses;

    // QAbstractItemModel interface
public:

    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    // QAbstractItemModel interface
public:
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;
};

class filtering : public QSortFilterProxyModel {
    Q_OBJECT
public:
    filtering(QAbstractItemModel* md,
              DBComms::ModelPtr curModel,
              QObject *parent = nullptr);


    // QSortFilterProxyModel interface
protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

private:
    DBComms::ModelPtr curModel;
};

#endif // SWITCHCONNSTABLEMODEL_H
