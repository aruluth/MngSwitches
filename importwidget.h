#ifndef IMPORTWIDGET_H
#define IMPORTWIDGET_H

#include "dbcomms.h"
#include <QPushButton>
#include <QRadioButton>
#include <QWidget>
#include <map>
#include "switchSpecific/AbstractSwitchParser.h"
#include "util/addnewuserdialog.h"

namespace Ui {
class ImportWidget;
}

class ImportWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ImportWidget(DBComms* db, QWidget *parent = nullptr);
    ~ImportWidget();

private slots:
    void on_bParse_clicked();

    void on_bErase_clicked();

    void on_bImport_clicked();
private:
    const DBComms::SwitchInfo& getSelectedSwitch() const;
    void eraseTable();
    Ui::ImportWidget *ui;
    DBComms* db;
    std::map<QStringView, std::reference_wrapper<const DBComms::SwitchInfo>> switches;
    std::map<QString, std::unique_ptr<AbstractSwitchParser>> parsers;
    QPushButton *createNewUserBtn(
        int row,
        const QString &userMac,
        const DBComms::SwitchInfo &sw,
        QRadioButton* btn);
    AddNewUserDialog *newUserDialog;
    auto subdialogAccept();
};

#endif // IMPORTWIDGET_H
