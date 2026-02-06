#ifndef ADDUSERFORM_H
#define ADDUSERFORM_H

#include "dbcomms.h"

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

private slots:
    void setSwitchesCompleter();
    void setBuildingsCompleter(const QString&);
    void setPortsCompleter(const QString&);
    void saveUserInfo();
};

#endif // ADDUSERFORM_H
