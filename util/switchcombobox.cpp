#include "switchcombobox.h"

SwitchComboBox::SwitchComboBox(DBComms* db,
                               bool usedSelectable,
                               QWidget* parent)
    : QComboBox(parent)
    , db(db)
{
    setModel(new SwitchListModel(db, usedSelectable, this));

    // let's hope that default val won't trigger curIndexChanged
    connect(this, &QComboBox::currentIndexChanged,
            this, [this](int index){
        emit switchSelected(currentSwitch());
    });
}

const DBComms::SwitchInfo& SwitchComboBox::currentSwitch()
{
    auto* m = qobject_cast<SwitchListModel*>(model());
    return m->getSwitch(currentIndex());
}

void SwitchComboBox::setAddrToLookUp(const DBComms::PhysAddress& addr)
{
    QSignalBlocker a(this);
    qobject_cast<SwitchListModel*>(model())
        ->filterByAddr(addr);
}

SwitchListModel::SwitchListModel(DBComms *db,
                                 bool usedSelectable,
                                 QWidget* parent)
    : QAbstractListModel(parent)
    , db(db)
    , usedSelectable(usedSelectable)
{
    selectedSwitches.reserve(db->getSwitches().size());
    for (const auto& s : db->getSwitches())
        selectedSwitches.emplace_back(s);
}

int SwitchListModel::rowCount(const QModelIndex &parent) const
{
    return selectedSwitches.size() + 1;
}

QVariant SwitchListModel::data(const QModelIndex &ind, int role) const
{
    if (role == Qt::DisplayRole) {
        int row = ind.row();
        if (row == 0) return tr("-- select a switch --");
        const auto& cur = selectedSwitches[row-1].get();
        return QString("%1 (%2)").arg(cur.title, cur.model);
    }
    return QVariant();
    flags(ind);
}

Qt::ItemFlags SwitchListModel::flags(const QModelIndex &ind) const
{
    if (ind.row() == 0)
        return Qt::ItemFlags();
    if (!usedSelectable)
        if (const auto& sw = selectedSwitches[ind.row()-1].get();
                sw.capacity <= sw.used)
            return Qt::ItemFlags();
    return QAbstractListModel::flags(ind);
}

void SwitchListModel::filterByAddr(const DBComms::PhysAddress &addr)
{
    beginResetModel();
    namespace views = std::ranges::views;
    const auto& switches = db->getSwitches();
    auto res = switches
               | views::filter([&](const auto& a){
                     return a.address.street == addr.street;});
    if (res.empty()) fillSelectionFromRange(switches);
    else {
        auto res2 = res
                    | views::filter([&](const auto& a){
                          return a.address.buildingID == addr.buildingID;});
        if (res2.empty()) fillSelectionFromRange(res);
        else fillSelectionFromRange(res2);
    }
    endResetModel();
}

const DBComms::SwitchInfo &SwitchListModel::getSwitch(int ind)
{
    if (ind == 0) return std::move(DBComms::SwitchInfo());
    return selectedSwitches[ind-1];
}
