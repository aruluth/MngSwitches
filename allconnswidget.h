#ifndef ALLCONNSWIDGET_H
#define ALLCONNSWIDGET_H

#include "dbcomms.h"
#include "util/addnewuserdialog.h"
#include "util/switcheslistmodel.h"

#include <QVBoxLayout>
#include <QWidget>

class AllConnsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AllConnsWidget(
        DBComms* db,
        SwitchesListModel* swlist,
        QWidget *parent = nullptr);

signals:
    void switchDoubleClicked(DBComms::SwitchPtr);
private:
    QVBoxLayout *vlayout;
    AddNewUserDialog *dialog;
};

#endif // ALLCONNSWIDGET_H
