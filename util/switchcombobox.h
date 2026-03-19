#ifndef SWITCHCOMBOBOX_H
#define SWITCHCOMBOBOX_H

#include <QComboBox>
#include "../dbcomms.h"

class SwitchComboBox : public QComboBox
{
    Q_OBJECT
public:
    SwitchComboBox(DBComms* db,
                   bool usedSelectable,
                   QWidget* parent = nullptr);

    DBComms::SwitchPtr currentSwitch() const;
private:
    DBComms* db;
public slots:
    void setAddrToLookUp(const DBComms::PhysAddress&);
signals:
    void switchSelected(DBComms::SwitchPtr);
};

class SwitchListModel : public QAbstractListModel {
    Q_OBJECT
public:
    SwitchListModel(DBComms* db,
                    bool usedSelectable,
                    QWidget* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& ind,
                  int role = Qt::DisplayRole) const override;

    Qt::ItemFlags flags(const QModelIndex& ind) const override;

    void filterByAddr(const DBComms::PhysAddress& addr);
    DBComms::SwitchPtr getSwitch(int) const;
private:
    DBComms* db;
    std::vector<
        DBComms::SwitchPtr>
        selectedSwitches;
    bool usedSelectable;

    template <typename T>
    void fillSelectionFromRange(T range) {
        selectedSwitches.clear();
        // selectedSwitches.reserve(range.size());
        for (auto s : range)
            selectedSwitches.push_back(s);
    }
};

#endif // SWITCHCOMBOBOX_H
