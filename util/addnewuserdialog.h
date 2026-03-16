#ifndef ADDNEWUSERDIALOG_H
#define ADDNEWUSERDIALOG_H

#include <QDialog>
#include "../dbcomms.h"
#include "userform.h"
#include "userhardwareform.h"

namespace Ui {
class AddNewUserDialog;
}

class AddNewUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddNewUserDialog(
        DBComms* db,
        QWidget *parent = nullptr);
    ~AddNewUserDialog();

    void presetMac(const QString& mac);
    void presetAddr(const DBComms::PhysAddress& addr);
    void presetUserID(int uid);
    void presetUserHw(const DBComms::UserHW& hw);

signals:
    void passUserData(QPair<int, DBComms::User>);
private slots:
    void accept() override;
private:
    Ui::AddNewUserDialog *ui;
    DBComms *db;
    UserHardwareForm *hwForm;
    UserForm *userForm;
};

#endif // ADDNEWUSERDIALOG_H
