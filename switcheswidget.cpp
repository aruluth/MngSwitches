#include "switcheswidget.h"
#include "ui_switchesform.h"

#include "util/addswitchdialog.h"

SwitchesWidget::SwitchesWidget(DBComms* db,
                               SwitchesListModel* swlm,
                               QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SwitchesForm)
    , db(db)
{
    ui->setupUi(this);
    table = new SwitchesTable(db, swlm, this);
    ui->verticalLayout->addWidget(table);
    ui->pushButton->setEnabled(false);
    table->setSelectionMode(QAbstractItemView::SingleSelection);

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