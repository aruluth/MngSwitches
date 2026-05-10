#ifndef SWITCHCOMBOBOX_H
#define SWITCHCOMBOBOX_H

#include <QComboBox>
#include <QSortFilterProxyModel>
#include "../dbcomms.h"
#include "switcheslistmodel.h"

class SwitchComboBox : public QComboBox
{
    Q_OBJECT
public:
    SwitchComboBox(SwitchesListModel* swlm,
                   bool usedSelectable,
                   QWidget* parent = nullptr);

    DBComms::SwitchPtr currentSwitch() const;

public slots:
    void setAddrToLookUp(const DBComms::PhysAddress&);
signals:
    void switchSelected(DBComms::SwitchPtr);
};

class SwitchListModel : public QSortFilterProxyModel {
    Q_OBJECT
public:
    SwitchListModel(SwitchesListModel* source,
                    bool usedSelectable,
                    QWidget* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& ind,
                  int role = Qt::DisplayRole) const override;

    Qt::ItemFlags flags(const QModelIndex& ind) const override;

    void sortByAddr(const DBComms::PhysAddress& addr);
    QModelIndex mapToSource(const QModelIndex &proxyIndex) const override;
    QModelIndex mapFromSource(const QModelIndex &sourceIndex) const override;

private:
    DBComms::PhysAddress filterAddr;
    bool usedSelectable;

protected:
    bool lessThan(const QModelIndex &source_left, const QModelIndex &source_right) const override;
};

#endif // SWITCHCOMBOBOX_H
