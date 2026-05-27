#include "switchestable.h"

#include "addreditor.h"

#include <QHBoxLayout>
#include <QLineEdit>

SwitchesTable::SwitchesTable(DBComms *db,
                             SwitchesListModel* swlm,
                             QWidget *parent)
    : db(db)
    , QTableView(parent)
{
    setModel(new SwitchesTableModel(db, swlm, this));
    // setModel(new SwitchesTableModel(db, this));
    resizeRowsToContents();
    resizeColumnsToContents();
    setSelectionBehavior(SelectRows);
    setItemDelegate(new SwitchesTableDelegate(db, this));
}

void SwitchesTable::scrollToSwitch(DBComms::SwitchPtr sw)
{
    auto* md = qobject_cast<SwitchesTableModel*>(model());
    auto ind = md->indexOfSwitch(sw);
    scrollTo(ind);
    selectRow(ind.row());
}

DBComms::SwitchPtr SwitchesTable::getSelected()
{
    auto selMod = selectionModel();
    if (!selMod->hasSelection())
        return {};
    auto selRows = selMod->selectedRows();
    auto ind = selRows.front();
    auto sw = ind.data(Qt::UserRole).value<DBComms::SwitchPtr>();
    return sw;
}

void SwitchesTable::addSwitch(DBComms::SwitchPtr sw)
{
    auto* md = qobject_cast<SwitchesTableModel*>(model());
    md->addSwitch(sw);
}

QWidget *SwitchesTableDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    int col = index.column();
    QWidget* res = nullptr;
    if (col == 2) {
        auto* le = new QLineEdit(parent);
        // le->setInputMask("009.009.009.009;_");
        le->setValidator(
            new QRegularExpressionValidator(
                QRegularExpression(
                    "^(((?!25?[6-9])[12]\\d|[1-9])?\\d\\.?\\b){4}$"),
                le));
        res = le;
    }
    if (col == 0 || col == 3)
        res = new QLineEdit(parent);
    if (col == 4)
        res = new AddrEditor(db, parent);
    if (res)
        res->setAutoFillBackground(true);
    return res;
}



void SwitchesTableDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    auto sw = db->getSwitches()[index.row()];
    int col = index.column();
    if (col == 0)
        qobject_cast<QLineEdit*>(editor)->setText(sw->title);
    if (col == 2)
        qobject_cast<QLineEdit*>(editor)->setText(sw->ip);
    if (col == 3)
        qobject_cast<QLineEdit*>(editor)->setText(sw->description);
    if (col == 4)
        qobject_cast<AddrEditor*>(editor)->setAddr(sw->address);
}

void SwitchesTableDelegate::setModelData(QWidget *editor,
                                         QAbstractItemModel *model,
                                         const QModelIndex &index) const
{
    auto* md = qobject_cast<SwitchesTableModel*>(model);
    auto old = db->getSwitches()[index.row()];
    DBComms::SwitchPtr sw  = std::make_shared<DBComms::SwitchInfo>(*old);
    int col  = index.column();

    if (col == 4) {
        auto addr = qobject_cast<AddrEditor*>(editor)->getAddr();
        if (addr.isValid())
            sw->address = addr;
    }
    else {
        auto* ed  = qobject_cast<QLineEdit*>(editor);
        auto text = ed->text();
        if (text.isEmpty()) return;
        if (col == 0) sw->title = text;
        if (col == 3) sw->description = text;
        if (col == 2 && ed->hasAcceptableInput())
            sw->ip = text;
    }
    model->setData(index, QVariant::fromValue(sw));
}

SwitchesTableDelegate::SwitchesTableDelegate(DBComms *db, QObject *parent)
    : QStyledItemDelegate(parent)
    , db(db)
{}



SwitchesTableModel::SwitchesTableModel(DBComms *db, SwitchesListModel *swlm, QWidget *parent)
    : QSortFilterProxyModel(parent)
{
    setSourceModel(swlm);
}

QModelIndex SwitchesTableModel::indexOfSwitch(DBComms::SwitchPtr sw) const {
    for (int i = 0; i < rowCount(); i++) {
        auto ind = index(i, 0);
        auto indsw = ind.data(Qt::UserRole)
                         .value<DBComms::SwitchPtr>();
        if (sw->mac == indsw->mac) // a hack since that table has its own container of switches
            return ind;
    }
    return {};
}

QModelIndex SwitchesTableModel::index(int row, int column, const QModelIndex &parent) const
{
    if (column == 0)
        return QSortFilterProxyModel::index(row, column, parent);
    return createIndex(row, column);
}

int SwitchesTableModel::columnCount(const QModelIndex &parent) const
{
    return 5;
}

QVariant SwitchesTableModel::data(const QModelIndex &index, int role) const
{
    auto row = index.row(), col = index.column();
    auto sind = mapToSource(index);
    auto sw = sind.data(Qt::UserRole)
                  .value<DBComms::SwitchPtr>();

    if (role == Qt::UserRole) return QVariant::fromValue(sw);
    if (role == Qt::ToolTipRole) return sind.data(role);
    if (role != Qt::DisplayRole) return {};

    switch (col) {
    case 0:
        return tr("%1 (%2/%3)").arg(sw->title)
            .arg(sw->used)
            .arg(sw->model->capacity);
    case 1:
        return sw->model->type;
    case 2:
        return QString("%1\n%2").arg(sw->mac, sw->ip);
    case 3:
        return sw->description;
    case 4:
        return QString("%1 %2").arg(sw->address.street,
                                    sw->address.buildingID);
    default:
        return {};
    }
}

bool SwitchesTableModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    auto sourceind = mapToSource(index);
    auto existingSwitch = sourceind
                              .data(Qt::UserRole)
                              .value<DBComms::SwitchPtr>();
    auto newSwitch = value.value<DBComms::SwitchPtr>();
    if (existingSwitch->address.street == newSwitch->address.street &&
        existingSwitch->address.buildingID == newSwitch->address.buildingID &&
        existingSwitch->description == newSwitch->description &&
        existingSwitch->ip == newSwitch->ip &&
        existingSwitch->title == newSwitch->title)
        return false;

    return sourceModel()->setData(
        sourceind,
        value,
        Qt::UserRole);
}

bool SwitchesTableModel::addSwitch(DBComms::SwitchPtr sw) {
    return qobject_cast<SwitchesListModel*>(sourceModel())->addRow(sw);
}

QVariant SwitchesTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Vertical) return {};
    if (role != Qt::DisplayRole) return {};

    switch (section) {
    case 0:
        return tr("Title (usage)");
    case 1:
        return tr("Model");
    case 2:
        return tr("IP&MAC addrs");
    case 3:
        return tr("Description");
    case 4:
        return tr("Location");
    default:
        return {};
    }
}

Qt::ItemFlags SwitchesTableModel::flags(const QModelIndex &index) const
{
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
}

QModelIndex SwitchesTableModel::mapToSource(const QModelIndex &proxyIndex) const
{
    auto ind = index(proxyIndex.row(), 0);
    return QSortFilterProxyModel::mapToSource(ind);
}

QModelIndex SwitchesTableModel::parent(const QModelIndex &child) const
{
    return {};
}
