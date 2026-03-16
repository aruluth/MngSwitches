#include "addnewuserdialog.h"
#include "ui_addnewuserdialog.h"
#include "../adduserform.h"

AddNewUserDialog::AddNewUserDialog(
    DBComms* db,
    QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddNewUserDialog)
    , db(db)
{
    ui->setupUi(this);
    userForm = new UserForm(db, this);
    hwForm = new UserHardwareForm(db, this);

    ui->verticalLayout->insertWidget(0, userForm);
    ui->verticalLayout->insertWidget(1, hwForm);
}

AddNewUserDialog::~AddNewUserDialog()
{
    delete ui;
}

void AddNewUserDialog::presetMac(const QString& mac) {
    hwForm->presetMac(mac);
}

void AddNewUserDialog::presetAddr(const DBComms::PhysAddress &addr)
{
    hwForm->presetAddr(addr);
}

void AddNewUserDialog::presetUserID(int uid)
{
    userForm->presetUserID(uid);
}

void AddNewUserDialog::presetUserHw(const DBComms::UserHW &hw)
{
    hwForm->presetHw(hw);
}

void AddNewUserDialog::accept() {
    auto user = userForm->user();
    auto desc = QString("%1 apt %2")
                    .arg(user.name)
                    .arg(hwForm->room());

    DBComms::UserHW hw{
        std::move(desc),
        hwForm->mac(),
        hwForm->address(),
        hwForm->room()
    };
    int uid = db->addUser(user);
    db->addUserHw(user, hw);
    emit passUserData({uid, std::move(user)});
    QDialog::accept();
}
