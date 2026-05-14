#ifndef SWITCHCOMBOBOX_H
#define SWITCHCOMBOBOX_H

#include <QComboBox>
#include <QIdentityProxyModel>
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

class SortedSwitchesProxyList : public QSortFilterProxyModel {
    Q_OBJECT
public:
    SortedSwitchesProxyList(SwitchesListModel* source,
                    bool usedSelectable,
                    QWidget* parent = nullptr);

    QVariant data(const QModelIndex& ind,
                  int role = Qt::DisplayRole) const override;

    Qt::ItemFlags flags(const QModelIndex& ind) const override;

    void sortByAddr(const DBComms::PhysAddress& addr);

private:
    DBComms::PhysAddress filterAddr;
    bool usedSelectable;

protected:
    bool lessThan(const QModelIndex &source_left, const QModelIndex &source_right) const override;
};

#endif // SWITCHCOMBOBOX_H
