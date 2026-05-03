#include "switchcombobox.h"

SwitchComboBox::SwitchComboBox(DBComms* db,
                               bool usedSelectable,
                               QWidget* parent)
    : QComboBox(parent)
    , db(db)
{
    setModel(new SwitchListModel(db, usedSelectable, this));
    setCurrentIndex(0);
    // let's hope that default val won't trigger curIndexChanged
    connect(this, &QComboBox::currentIndexChanged,
            this, [this](int index){
        emit switchSelected(currentSwitch());
    });
}

DBComms::SwitchPtr SwitchComboBox::currentSwitch() const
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
    int row = ind.row();
    auto cur = getSwitch(ind.row());
    if (role == Qt::DisplayRole) {
        if (!cur) return tr("-- select a switch --");
        return QString("%1 (%2)").arg(cur->title, cur->model->type);
    }
    if (role == Qt::ToolTipRole) {
        if (cur)
            return tr("%1 (%2)\n"
                      "%3\n"
                      "Install location: %4 %5\n"
                      "MAC: %6\n"
                      "IP: %7\n"
                      "Ports: %8/%9 used.").arg(
                cur->title,
                cur->model->type,
                cur->description,
                cur->address.street,
                cur->address.buildingID,
                cur->mac,
                cur->ip).arg(
                cur->used).arg(
                cur->model->capacity);
    }
    return QVariant();
}

Qt::ItemFlags SwitchListModel::flags(const QModelIndex &ind) const
{
    if (ind.row() == 0)
        return Qt::ItemFlags();
    if (!usedSelectable)
        if (auto sw = selectedSwitches[ind.row()-1];
                sw->model->capacity <= sw->used)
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
                     return a->address.street == addr.street;});
    if (res.empty()) fillSelectionFromRange(switches);
    else {
        auto res2 = res
                    | views::filter([&](const auto& a){
                          return a->address.buildingID == addr.buildingID;});
        if (res2.empty()) fillSelectionFromRange(res);
        else fillSelectionFromRange(res2);
    }
    endResetModel();
}

DBComms::SwitchPtr SwitchListModel::getSwitch(int ind) const
{
    if (ind == 0) return nullptr;
    return selectedSwitches[ind-1];
}
