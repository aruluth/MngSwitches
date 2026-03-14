#include "selectswitchform.h"
#include "ui_selectswitchform.h"

SelectSwitchForm::SelectSwitchForm(DBComms* db, QWidget *parent)
    : QWidget(parent)
    , db(db)
    , ui(new Ui::SelectSwitchForm)
{
    ui->setupUi(this);
}

SelectSwitchForm::~SelectSwitchForm()
{
    delete ui;
}

void SelectSwitchForm::setSwitchesCompleter()
{

}

void SelectSwitchForm::setPortsCompleter()
{

}
