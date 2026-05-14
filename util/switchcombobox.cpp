#include "switchcombobox.h"

SwitchComboBox::SwitchComboBox(SwitchesListModel *swlm,
                               bool usedSelectable,
                               QWidget* parent)
    : QComboBox(parent)
{
    setModel(new SortedSwitchesProxyList(swlm, false, this));
    setCurrentIndex(-1);
    setPlaceholderText(tr("-- select a switch --"));

    connect(this, &QComboBox::currentIndexChanged,
            this, [this](int index){
        emit switchSelected(currentSwitch());
    });
}

DBComms::SwitchPtr SwitchComboBox::currentSwitch() const
{
    return currentData(Qt::UserRole).value<DBComms::SwitchPtr>();
}

void SwitchComboBox::setAddrToLookUp(const DBComms::PhysAddress& addr)
{
    // QSignalBlocker a(this);
    qobject_cast<SortedSwitchesProxyList*>(model())
        ->sortByAddr(addr);
}

SortedSwitchesProxyList::SortedSwitchesProxyList(
    SwitchesListModel *source,
    bool usedSelectable,
    QWidget *parent)
    : QSortFilterProxyModel(parent)
    , usedSelectable(usedSelectable)
{
    setSourceModel(source);
}

QVariant SortedSwitchesProxyList::data(const QModelIndex &ind, int role) const
{
    if (role == Qt::DisplayRole) {
        auto sind = mapToSource(ind);
        auto cur = sind.data(Qt::UserRole)
                       .value<DBComms::SwitchPtr>();
        return QString("%1 (%2)").arg(cur->title, cur->model->type);
    }

    return QSortFilterProxyModel::data(ind, role);
}

Qt::ItemFlags SortedSwitchesProxyList::flags(const QModelIndex &ind) const
{
    if (!usedSelectable)
        if (auto sw = data(ind, Qt::UserRole).value<DBComms::SwitchPtr>();
                sw->model->capacity <= sw->used)
            return Qt::ItemFlags();
    return QSortFilterProxyModel::flags(ind);
}

void SortedSwitchesProxyList::sortByAddr(const DBComms::PhysAddress &addr)
{
    filterAddr = addr;
    sort(0);
}

bool SortedSwitchesProxyList::lessThan(const QModelIndex &source_left, const QModelIndex &source_right) const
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