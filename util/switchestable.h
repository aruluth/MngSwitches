#ifndef SWITCHESTABLE_H
#define SWITCHESTABLE_H

#include <QSortFilterProxyModel>
#include <QStyledItemDelegate>
#include <QTableView>
#include "../dbcomms.h"
#include "switcheslistmodel.h"

class SwitchesTable : public QTableView
{
    Q_OBJECT
public:
    SwitchesTable(DBComms* db,
                  SwitchesListModel* swlm,
                  QWidget* parent);
    
    void scrollToSwitch(DBComms::SwitchPtr);
    DBComms::SwitchPtr getSelected();

public slots:
    void addSwitch(DBComms::SwitchPtr);
private:
    DBComms* db;
};

class SwitchesTableDelegate : public QStyledItemDelegate {

    Q_OBJECT
    // QAbstractItemDelegate interface
public:
    SwitchesTableDelegate(DBComms *db, QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
private:
    DBComms* db;
};

class WIPSwitchesTableModel : public QSortFilterProxyModel {
    Q_OBJECT
public:
    WIPSwitchesTableModel(DBComms* db,
                          SwitchesListModel* swlm,
                          QWidget* parent)
        : QSortFilterProxyModel(parent)
    {
        setSourceModel(swlm);
    }

    QModelIndex indexOfSwitch(DBComms::SwitchPtr sw) const {
        for (int i = 0; i < rowCount(); i++) {
            auto ind = index(i, 0);
            auto indsw = ind.data(Qt::UserRole)
                         .value<DBComms::SwitchPtr>();
            if (sw->mac == indsw->mac) // a hack since that table has its own container of switches
                return ind;
        }
        return {};
    }

    QModelIndex index(int row,
                      int column,
                      const QModelIndex &parent = QModelIndex()) const override
    {
        if (column == 0)
            return QSortFilterProxyModel::index(row, column, parent);
        return createIndex(row, column);
    }

    int columnCount(const QModelIndex &parent) const override
    {
        return 5;
    }

    QVariant data(const QModelIndex &index, int role) const override
    {
        auto row = index.row(), col = index.column();
        auto sind = mapToSource(index);
        auto sw = sind.data(Qt::UserRole)
                      .value<DBComms::SwitchPtr>();

        if (role == Qt::UserRole) return QVariant::fromValue(sw);
        if (role == Qt::ToolTipRole) return sind.data(role);
        if (role != Qt::DisplayRole) return {};

        switch (col) {
        case 0:
            return tr("%1 (%2/%3)").arg(sw->title)
                .arg(sw->used)
                .arg(sw->model->capacity);
        case 1:
            return sw->model->type;
        case 2:
            return QString("%1\n%2").arg(sw->mac, sw->ip);
        case 3:
            return sw->description;
        case 4:
            return QString("%1 %2").arg(sw->address.street,
                                        sw->address.buildingID);
        default:
            return {};
        }
    }
    bool setData(const QModelIndex &index, const QVariant &value, int role) override
    {
        auto sourceind = mapToSource(index);
        auto existingSwitch = sourceind
                                  .data(Qt::UserRole)
                                  .value<DBComms::SwitchPtr>();
        auto newSwitch = value.value<DBComms::SwitchPtr>();
        if (existingSwitch->address.street == newSwitch->address.street &&
            existingSwitch->address.buildingID == newSwitch->address.buildingID &&
            existingSwitch->description == newSwitch->description &&
            existingSwitch->ip == newSwitch->ip &&
            existingSwitch->title == newSwitch->title)
            return false;

        return sourceModel()->setData(
            sourceind,
            value,
            Qt::UserRole);
    }

    bool addSwitch(DBComms::SwitchPtr sw) {
        return qobject_cast<SwitchesListModel*>(sourceModel())->addRow(sw);
    }

    QVariant headerData(int section, Qt::Orientation orientation, int role) const override
    {
        if (orientation == Qt::Vertical) return {};
        if (role != Qt::DisplayRole) return {};

        switch (section) {
        case 0:
            return tr("Title (usage)");
        case 1:
            return tr("Model");
        case 2:
            return tr("IP&MAC addrs");
        case 3:
            return tr("Description");
        case 4:
            return tr("Location");
        default:
            return {};
        }
    }
    Qt::ItemFlags flags(const QModelIndex &index) const override
    {
        return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
    }

    QModelIndex mapToSource(const QModelIndex &proxyIndex) const override
    {
        auto ind = index(proxyIndex.row(), 0);
        return QSortFilterProxyModel::mapToSource(ind);
    }

    QModelIndex parent(const QModelIndex &child) const override
    {
        return {};
    }
};

#endif // SWITCHESTABLE_H
