#include "userswidget.h"
#include "ui_userswidget.h"
#include "util/userform.h"

UsersWidget::UsersWidget(DBComms* db, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::UsersWidget)
{
    ui->setupUi(this);

    userform = new UserForm(db, this);
    uhform = new UserHardwareForm(db, this);
    switchSelect = new SwitchComboBox(db, true, this);

    ui->vl->insertWidget(0, switchSelect);

    ui->horizontalLayout->insertWidget(0, userform);
    ui->horizontalLayout->insertWidget(1, uhform);

    ui->bRemUH->setForegroundRole(QPalette::Highlight);
    ui->bRemUser->setForegroundRole(QPalette::Highlight);

    model = new UsersTableModel(db, this);

    ui->tableView->setModel(model);

    connect(ui->bClear, &QPushButton::clicked,
            this, &UsersWidget::clear);
    connect(ui->bSearch, &QPushButton::clicked,
            this, &UsersWidget::updateFilters);
    connect(ui->bRemUser, &QPushButton::clicked,
            this, &UsersWidget::deleteUser);
    connect(ui->bRemUH, &QPushButton::clicked,
            this, &UsersWidget::deleteUserHw);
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

}

void UsersWidget::deleteUserHw()
{

}

void UsersWidget::clear()
{

}
