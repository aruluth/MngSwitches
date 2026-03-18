#ifndef ADDUSERFORM_H
#define ADDUSERFORM_H

#include "dbcomms.h"
#include "util/switchcombobox.h"
#include "util/userform.h"
#include "util/userhardwareform.h"

#include <QComboBox>
#include <QSqlDatabase>
#include <QWidget>

namespace Ui {
class AddUserForm;
}

class AddUserForm : public QWidget
{
    Q_OBJECT

public:
    explicit AddUserForm(
        DBComms* db,
        QWidget *parent = nullptr);
    ~AddUserForm();

private:
    Ui::AddUserForm *ui;
    DBComms* db;
    
    UserForm *fUser;
    UserHardwareForm *fHardware;
    SwitchComboBox* switchBox;
private slots:
    // void setSwitchesCompleter(const DBComms::PhysAddress&);
    void setPortsCompleter(const DBComms::SwitchInfo&);
    void saveUserInfo();
};

#endif // ADDUSERFORM_H
