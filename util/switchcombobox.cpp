#include "switchcombobox.h"

SwitchComboBox::SwitchComboBox(SwitchesListModel *swlm,
                               bool usedSelectable,
                               QWidget* parent)
    : QComboBox(parent)
{
    setModel(new SwitchListModel(swlm, usedSelectable, this));
    setCurrentIndex(0);
    // let's hope that default val won't trigger curIndexChanged
    connect(this, &QComboBox::currentIndexChanged,
            this, [this](int index){
        emit switchSelected(currentSwitch());
    });
}

DBComms::SwitchPtr SwitchComboBox::currentSwitch() const
{
    // auto* m = qobject_cast<SwitchListModel*>(model());
    if (currentIndex() == 0)
        return nullptr;
    return currentData(Qt::UserRole).value<DBComms::SwitchPtr>();
}

void SwitchComboBox::setAddrToLookUp(const DBComms::PhysAddress& addr)
{
    QSignalBlocker a(this);
    qobject_cast<SwitchListModel*>(model())
        ->sortByAddr(addr);
}

// SwitchListModel::SwitchListModel(DBComms *db,
//                                  bool usedSelectable,
//                                  QWidget* parent)
//     : QSortFilterProxyModel(parent)
//     , db(db)
//     , usedSelectable(usedSelectable)
// {
//     // setSourceModel()

//     selectedSwitches.reserve(db->getSwitches().size());
//     for (const auto& s : db->getSwitches())
//         selectedSwitches.emplace_back(s);
// }

SwitchListModel::SwitchListModel(SwitchesListModel *source,
                                 bool usedSelectable,
                                 QWidget *parent)
    : QSortFilterProxyModel(parent)
    // , db(db)
    , usedSelectable(usedSelectable)
{
    setSourceModel(source);
}



int SwitchListModel::rowCount(const QModelIndex &parent) const
{
    return QSortFilterProxyModel::rowCount(parent) + 1;
    // return selectedSwitches.size() + 1;
}

QVariant SwitchListModel::data(const QModelIndex &ind, int role) const
{
    if (ind.row() == 0){
        if (role == Qt::DisplayRole)
            return tr("-- select a switch --");
        return {};
    }

    if (role == Qt::DisplayRole) {
        auto cur = QSortFilterProxyModel::data(ind, Qt::UserRole)
                       .value<DBComms::SwitchPtr>();
        return QString("%1 (%2)").arg(cur->title, cur->model->type);
    }

    return QSortFilterProxyModel::data(ind, role);
}

Qt::ItemFlags SwitchListModel::flags(const QModelIndex &ind) const
{
    if (ind.row() == 0)
        return Qt::ItemFlags();
    if (!usedSelectable)
        if (auto sw = data(ind, Qt::UserRole).value<DBComms::SwitchPtr>();
                sw->model->capacity <= sw->used)
            return Qt::ItemFlags();
    return QSortFilterProxyModel::flags(ind);
}

void SwitchListModel::sortByAddr(const DBComms::PhysAddress &addr)
{
    filterAddr = addr;
    sort(0);
}


QModelIndex SwitchListModel::mapToSource(const QModelIndex &proxyIndex) const
{
    auto ind = index(proxyIndex.row() - 1,
                     proxyIndex.column(),
                     proxyIndex.parent());
    return QSortFilterProxyModel::mapToSource(ind);
}

QModelIndex SwitchListModel::mapFromSource(const QModelIndex &sourceIndex) const
{
    auto ind = QSortFilterProxyModel::mapToSource(sourceIndex);
    return index(ind.row() + 1,
                 ind.column(),
                 ind.parent());
}

// bool SwitchListModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
// {

//     const auto& switches = db->getSwitches();
//     auto res = switches
//                | views::filter([&](const auto& a){
//                      return a->address.street == addr.street;});
//     if (res.empty()) fillSelectionFromRange(switches);
//     else {
//         auto res2 = res
//                     | views::filter([&](const auto& a){
//                           return a->address.buildingID == addr.buildingID;});
//         if (res2.empty()) fillSelectionFromRange(res);
//         else fillSelectionFromRange(res2);
//     }
// }

bool SwitchListModel::lessThan(const QModelIndex &source_left, const QModelIndex &source_right) const
{
    auto left  = sourceModel()->data(source_left, Qt::UserRole)
                    .value<DBComms::SwitchPtr>();
    auto right = sourceModel()->data(source_right, Qt::UserRole)
                    .value<DBComms::SwitchPtr>();
    auto similarity = [&addr = this->filterAddr](DBComms::SwitchPtr sw) {
        if (sw->address.street == addr.street) {
            if (sw->address.buildingID == addr.buildingID)
                return 0;
            return 1;
        }
        return 2;
    };
    return similarity(left) < similarity(right);
}