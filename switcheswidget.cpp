#include "switcheswidget.h"
#include "ui_switchesform.h"

#include <QSqlRelationalTableModel>

#include "util/addswitchdialog.h"

SwitchesWidget::SwitchesWidget(DBComms* db, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SwitchesForm)
    , db(db)
{
    ui->setupUi(this);
    table = new SwitchesTable(db, this);
    ui->verticalLayout->addWidget(table);
    ui->pushButton->setEnabled(false);

    connect(ui->pushButton_2, &QPushButton::clicked, this, [=, this]{
        auto* a = new AddSwitchDialog(db, this);
        connect(a, &AddSwitchDialog::sendSwitch,
                table, &SwitchesTable::addSwitch);
        a->open();
    });
}

SwitchesWidget::~SwitchesWidget()
{
    delete ui;
}

void SwitchesWidget::selectSwitch(DBComms::SwitchPtr sw)
{
    table->scrollToSwitch(sw);
}