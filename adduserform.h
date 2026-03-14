#ifndef ADDUSERFORM_H
#define ADDUSERFORM_H

#include "dbcomms.h"
#include "util/userform.h"
#include "util/userhardwareform.h"

#include <QComboBox>
#include <QSqlDatabase>
#include <QWidget>

namespace Ui {
class AddUserForm;
}

class CustomCBox : public QComboBox {
public:
    CustomCBox(QWidget*, QStringList);

    void keyPressEvent(QKeyEvent*);
};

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
    
    CustomCBox *lStreet;
    UserForm *fUser;
    UserHardwareForm *fHardware;
private slots:
    void setSwitchesCompleter();
    void setSwitchesCompleter(const DBComms::PhysAddress&);
    void setBuildingsCompleter(const QString&);
    void setPortsCompleter(const QString&);
    void saveUserInfo();
};

#endif // ADDUSERFORM_H
