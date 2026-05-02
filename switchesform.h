#ifndef SWITCHESFORM_H
#define SWITCHESFORM_H

#include "dbcomms.h"
#include "util/switchestable.h"

#include <QWidget>

namespace Ui {
class SwitchesForm;
}

class SwitchesForm : public QWidget
{
    Q_OBJECT

public:
    explicit SwitchesForm(DBComms* db, QWidget *parent = nullptr);
    ~SwitchesForm();
    void selectSwitch(DBComms::SwitchPtr);

private:
    Ui::SwitchesForm *ui;
    DBComms* db;
    SwitchesTable* table;
};

#endif // SWITCHESFORM_H
