#ifndef IMPORTWIDGET_H
#define IMPORTWIDGET_H

#include "dbcomms.h"
#include <QPushButton>
#include <QRadioButton>
#include <QWidget>
#include <map>
#include "switchSpecific/AbstractSwitchDriver.h"
#include "util/addnewuserdialog.h"
#include "util/switchcombobox.h"

namespace Ui {
class ImportWidget;
}

class ImportWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ImportWidget(DBComms* db,
                          SwitchesListModel* swlm,
                          QWidget *parent = nullptr);
    ~ImportWidget();

private slots:
    void on_bParse_clicked();

    void on_bErase_clicked();

    void on_bImport_clicked();
private:
    void eraseTable();
    Ui::ImportWidget *ui;
    DBComms* db;
    std::map<QString, std::unique_ptr<AbstractSwitchDriver>> parsers;
    QPushButton *createNewUserBtn(
        int row,
        const QString &userMac,
        DBComms::SwitchPtr sw,
        QRadioButton* btn);
    AddNewUserDialog *newUserDialog;
    auto subdialogAccept();
    SwitchComboBox* switchesBox;
};

#endif // IMPORTWIDGET_H
