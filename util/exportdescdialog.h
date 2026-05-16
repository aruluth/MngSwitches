#ifndef EXPORTDESCDIALOG_H
#define EXPORTDESCDIALOG_H

#include <QDialog>
#include "../dbcomms.h"
#include "../switchSpecific/AbstractSwitchDriver.h"

namespace Ui {
class ExportDescDialog;
}

class ExportDescDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ExportDescDialog(
        DBComms* db,
        DBComms::SwitchPtr sw,
        QWidget *parent = nullptr);
    ~ExportDescDialog();

private:
    Ui::ExportDescDialog *ui;
    DBComms* db;
    DBComms::SwitchPtr sw;
    std::map<QString,
             std::unique_ptr<AbstractSwitchDriver>> drivers;

private slots:
    void clearSet(Qt::CheckState);
};

#endif // EXPORTDESCDIALOG_H
