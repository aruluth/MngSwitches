#include "switcheswidget.h"
#include "ui_switcheswidget.h"

#include "util/addswitchdialog.h"
#include "util/exportdescdialog.h"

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
    ui->bAddModel->setEnabled(false);
    table->setSelectionMode(QAbstractItemView::SingleSelection);

    connect(ui->bAddSwitch, &QPushButton::clicked, this, [=, this]{
        auto* a = new AddSwitchDialog(db, this);
        connect(a, &AddSwitchDialog::sendSwitch,
                table, &SwitchesTable::addSwitch);
        a->open();
    });

    connect(ui->bExport, &QPushButton::clicked,
            this, &SwitchesWidget::exportClicked);
}

SwitchesWidget::~SwitchesWidget()
{
    delete ui;
}

void SwitchesWidget::selectSwitch(DBComms::SwitchPtr sw)
{
    table->scrollToSwitch(sw);
}

void SwitchesWidget::exportClicked()
{
    auto sw = table->getSelected();
    if (!sw) return;
    auto* dialog = new ExportDescDialog(db, sw, this);
    dialog->show();
    connect(dialog, &QDialog::finished, dialog, &QDialog::deleteLater);
}