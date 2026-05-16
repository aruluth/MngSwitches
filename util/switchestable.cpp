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
    setModel(new WIPSwitchesTableModel(db, swlm, this));
    // setModel(new SwitchesTableModel(db, this));
    resizeRowsToContents();
    resizeColumnsToContents();
    setSelectionBehavior(SelectRows);
    setItemDelegate(new SwitchesTableDelegate(db, this));
}

void SwitchesTable::scrollToSwitch(DBComms::SwitchPtr sw)
{
    auto* md = qobject_cast<WIPSwitchesTableModel*>(model());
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
    auto* md = qobject_cast<WIPSwitchesTableModel*>(model());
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
    auto* md = qobject_cast<WIPSwitchesTableModel*>(model);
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


