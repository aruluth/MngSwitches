#ifndef IMPORTWIDGET_H
#define IMPORTWIDGET_H

#include "dbcomms.h"
#include <QWidget>
#include <map>
#include "switchSpecific/AbstractSwitchParser.h"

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
    Ui::ImportWidget *ui;
    DBComms* db;
    std::map<QString, std::unique_ptr<AbstractSwitchParser>> parsers;
};

#endif // IMPORTWIDGET_H
