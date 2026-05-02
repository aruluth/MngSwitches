#include "switchesform.h"
#include "ui_switchesform.h"

#include <QSqlRelationalTableModel>

SwitchesForm::SwitchesForm(DBComms* db, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SwitchesForm)
    , db(db)
{
    ui->setupUi(this);
    table = new SwitchesTable(db, this);
    ui->verticalLayout->addWidget(table);
}

SwitchesForm::~SwitchesForm()
{
    delete ui;
}

void SwitchesForm::selectSwitch(DBComms::SwitchPtr sw)
{
    table->scrollToSwitch(sw);
}
