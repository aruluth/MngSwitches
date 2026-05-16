#include "addreditor.h"

#include <QHBoxLayout>
#include <QAbstractItemView>

AddrEditor::AddrEditor(DBComms* db, QWidget *parent)
    : QWidget(parent)
    , db(db)
{
    auto* l = new QHBoxLayout(this);
    street = new StreetComboBox(this, db->getStreetList());
    building = new QLineEdit(this);

    street->view()->setMinimumWidth(street->sizeHint().width());
    l->setContentsMargins(0,0,0,0);
    l->setSpacing(0);

    l->addWidget(street);
    l->addWidget(building);
    setLayout(l);
    setTabOrder(street, building);
}

void AddrEditor::setAddr(const DBComms::PhysAddress& addr)
{
    street->setCurrentIndex(
        street->findText(addr.street));
    building->setText(addr.buildingID);
}

DBComms::PhysAddress AddrEditor::getAddr() const
{
    return {
        street->currentText(),
        building->text()
    };
}
