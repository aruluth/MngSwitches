#ifndef ADDSWITCHDIALOG_H
#define ADDSWITCHDIALOG_H

#include <QComboBox>
#include <QDialog>
#include "../dbcomms.h"
#include "addreditor.h"

namespace Ui {
class AddSwitchDialog;
}

class AddSwitchDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddSwitchDialog(DBComms* db,
                             QWidget *parent = nullptr);
    ~AddSwitchDialog();

signals:
    void sendSwitch(DBComms::SwitchPtr);

public slots:
    void accept() override;

private:
    Ui::AddSwitchDialog *ui;
    QComboBox *modComboBox;
    DBComms::SwitchPtr getSwitch();
    AddrEditor *addrEditor;
};

#endif // ADDSWITCHDIALOG_H
