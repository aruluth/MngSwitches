#ifndef ADDUSERFORM_H
#define ADDUSERFORM_H

#include "dbcomms.h"
#include "util/switchcombobox.h"
#include "util/userform.h"
#include "util/userhardwareform.h"

// #include <QComboBox>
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
        SwitchesListModel* swlm,
        QWidget *parent = nullptr);
    ~AddUserForm();

private:
    Ui::AddUserForm *ui;
    DBComms* db;
    
    UserForm *fUser;
    UserHardwareForm *fHardware;
    SwitchComboBox* switchBox;

signals:
    void switchUpdated(DBComms::SwitchPtr);
private slots:
    // void setSwitchesCompleter(const DBComms::PhysAddress&);
    void setPortsCompleter(DBComms::SwitchPtr);
    void saveUserInfo();
};

#endif // ADDUSERFORM_H
