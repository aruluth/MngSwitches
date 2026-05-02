#ifndef SWITCHESTABLE_H
#define SWITCHESTABLE_H

#include <QObject>
#include <QStyledItemDelegate>
#include <QTableView>
#include <QWidget>
#include "../dbcomms.h"
#include "streetcombobox.h"

class SwitchesTable : public QTableView
{
    Q_OBJECT
public:
    SwitchesTable(DBComms* db, QWidget* parent);
    
    void scrollToSwitch(DBComms::SwitchPtr);
private:
    DBComms* db;
};

class SwitchesTableModel : public QAbstractTableModel
{
    Q_OBJECT
    // QAbstractItemModel interface
public:
    SwitchesTableModel(DBComms* db, QWidget* parent);

    QModelIndex indexOfSwitch(DBComms::SwitchPtr) const;
    int rowCount(const QModelIndex &parent) const override;
    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;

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

class AddrEditor : public QWidget {
    Q_OBJECT

public:
    AddrEditor(QWidget* parent, DBComms* db);
    void setAddr(const DBComms::PhysAddress&);
    DBComms::PhysAddress getAddr() const;

private:
    StreetComboBox* street;
    QLineEdit* building;
    DBComms* db;
};

#endif // SWITCHESTABLE_H
