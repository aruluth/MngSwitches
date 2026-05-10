#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "adduserform.h"
#include "dbcomms.h"
#include "allconnswidget.h"
#include "importwidget.h"
#include "userswidget.h"
#include "switcheswidget.h"

#include <QHBoxLayout>
#include <QMainWindow>
#include <QStackedWidget>
#include <QAction>
#include <QListWidget>
#include <QPushButton>
#include <QSqlDatabase>

// анализ автоматизируемого бизнес-процесса
// нумерация начинаетс я после введения
// руководство пользователя <- итог как выглядит
// дополнить описания всех полей таблиц
//
// почему запросы такие, вынести в приложение


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleSwitchDoubleClick(DBComms::SwitchPtr);
private:
    Ui::MainWindow *ui;
    QStackedWidget *stackedWidget;
    QHBoxLayout *horizontalLayout;
    QAction *aAddUser;
    QAction *aConnections;
    QListWidget *listWidget;
    QPushButton *bAddUser;
    QPushButton *bSwitchConnections;
    AddUserForm *wAddUser;
    AllConnsWidget *wAllConnections;
    QPushButton *bImport;
    ImportWidget *wImport;
    QPushButton *bUsers;
    UsersWidget *wUsers;
    QPushButton *bSwitches;
    SwitchesWidget *wSwitches;

    DBComms *db;
    SwitchesListModel *switches;
};
#endif // MAINWINDOW_H
