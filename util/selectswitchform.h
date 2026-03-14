#ifndef SELECTSWITCHFORM_H
#define SELECTSWITCHFORM_H

#include <QWidget>
#include "../dbcomms.h"

namespace Ui {
class SelectSwitchForm;
}

class SelectSwitchForm : public QWidget
{
    Q_OBJECT

public:
    explicit SelectSwitchForm(DBComms* db, QWidget *parent = nullptr);
    ~SelectSwitchForm();
    QString switchTitle();
    QString port();

private:
    DBComms* db;
    Ui::SelectSwitchForm *ui;

public slots:
    void setSwitchesCompleter();

private slots:
    void setPortsCompleter();
};

#endif // SELECTSWITCHFORM_H
