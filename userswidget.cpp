#include "userswidget.h"
#include "ui_userswidget.h"
#include "util/userform.h"

#include <QSqlRelationalTableModel>

UsersWidget::UsersWidget(DBComms* db,
                         SwitchesListModel *swlm,
                         QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::UsersWidget)
{
    ui->setupUi(this);

    userform = new UserForm(db, this);
    uhform = new UserHardwareForm(db, this);
    switchSelect = new SwitchComboBox(swlm, true, this);

    ui->vl->insertWidget(0, switchSelect);

    ui->horizontalLayout->insertWidget(0, userform);
    ui->horizontalLayout->insertWidget(1, uhform);

    ui->bRemUH->setForegroundRole(QPalette::Highlight);
    ui->bRemUH->setForegroundRole(QPalette::Highlight);

    model = new UsersTableModel(db, this);

    ui->tableView->setModel(model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);

    connect(ui->bClear, &QPushButton::clicked,
            this, &UsersWidget::clear);
    connect(ui->bSearch, &QPushButton::clicked,
            this, &UsersWidget::updateFilters);
    connect(ui->bRemUser, &QPushButton::clicked,
            this, &UsersWidget::deleteUser);
    connect(ui->bRemUH, &QPushButton::clicked,
            this, &UsersWidget::deleteUserHw);

    connect(userform, &UserForm::textChanged,
            this, &UsersWidget::updateFilters);
    connect(uhform, &UserHardwareForm::textChanged,
            this, &UsersWidget::updateFilters);
    connect(switchSelect, &QComboBox::currentIndexChanged,
            this, &UsersWidget::updateFilters);
}

UsersWidget::~UsersWidget()
{
    delete ui;
}

void UsersWidget::updateFilters() {
    DBComms::User user{userform->user()};
    DBComms::UserHW hw{
        "",
        uhform->mac(),
        uhform->address(),
        uhform->room()
    };
    auto sw = switchSelect->currentSwitch();
    model->updateFilters(user, hw, sw);
}

void UsersWidget::deleteUser()
{
    // auto u = userform->user();
    auto* selModel = ui->tableView->selectionModel();
    if (!selModel->hasSelection()) return;
    auto indexes = selModel->selectedRows();
    foreach (auto& i, indexes) {
        model->deleteUserAt(i.row());
    }
}

void UsersWidget::deleteUserHw()
{
    auto* selModel = ui->tableView->selectionModel();
    if (!selModel->hasSelection()) return;
    auto indexes = selModel->selectedRows();
    foreach (auto& i, indexes) {
        model->deleteUserHwAt(i.row());
    }
}

void UsersWidget::clear()
{
    model->clear();
    userform->clear();
    switchSelect->setCurrentIndex(-1);
    uhform->clear();
}
