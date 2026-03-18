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

    const DBComms::SwitchInfo& currentSwitch();
private:
    DBComms* db;
public slots:
    void setAddrToLookUp(const DBComms::PhysAddress&);
signals:
    void switchSelected(const DBComms::SwitchInfo&);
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
    const DBComms::SwitchInfo& getSwitch(int);
private:
    DBComms* db;
    std::vector<
        std::reference_wrapper<const DBComms::SwitchInfo>>
        selectedSwitches;
    bool usedSelectable;

    template <typename T>
    void fillSelectionFromRange(T range) {
        selectedSwitches.clear();
        // selectedSwitches.reserve(range.size());
        for (const auto& s : range)
            selectedSwitches.emplace_back(s);
    }
};

#endif // SWITCHCOMBOBOX_H
