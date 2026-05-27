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

class SwitchesTableModel : public QSortFilterProxyModel {
    Q_OBJECT
public:

    SwitchesTableModel(DBComms* db,
                       SwitchesListModel* swlm,
                       QWidget* parent);

    QModelIndex indexOfSwitch(DBComms::SwitchPtr sw) const;

    QModelIndex index(int row,
                      int column,
                      const QModelIndex &parent = QModelIndex()) const override;

    int columnCount(const QModelIndex &parent) const override;

    QVariant data(const QModelIndex &index, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;

    bool addSwitch(DBComms::SwitchPtr sw);

    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    QModelIndex mapToSource(const QModelIndex &proxyIndex) const override;

    QModelIndex parent(const QModelIndex &child) const override;
};

#endif // SWITCHESTABLE_H
