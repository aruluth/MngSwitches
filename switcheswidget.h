#ifndef SWITCHESWIDGET_H
#define SWITCHESWIDGET_H

#include "dbcomms.h"
#include "util/switchestable.h"

#include <QWidget>

namespace Ui {
class SwitchesForm;
}

class SwitchesWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SwitchesWidget(DBComms* db, SwitchesListModel *swlm, QWidget *parent = nullptr);
    ~SwitchesWidget();
    void selectSwitch(DBComms::SwitchPtr);

private:
    Ui::SwitchesForm *ui;
    DBComms* db;
    SwitchesTable* table;

private slots:
    void exportClicked();
};

#endif // SWITCHESWIDGET_H
