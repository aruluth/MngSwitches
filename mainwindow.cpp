#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "adduserform.h"
#include "importwidget.h"
#include "userswidget.h"
#include <QLayout>
#include <QStackedWidget>
#include <QStackedLayout>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{

    ui->setupUi(this);
    auto openfile = QFileDialog::getOpenFileName(
        this,
        tr("Open sqlite db file..."),
        ".",
        "db (*.sqlite)");

    db = new DBComms(openfile, this);
    switches = new SwitchesListModel(db, this);

    stackedWidget = ui->stackedWidget;

    bAddUser = new QPushButton(tr("Add user && connect"), this);
    bSwitchConnections = new QPushButton(tr("Open Connections Table"), this);
    bImport = new QPushButton(tr("Import ARP table from switch"), this);
    bUsers = new QPushButton(tr("All users"), this);
    bSwitches = new QPushButton(tr("Switch menu"), this);

    ui->verticalLayout->addWidget(bUsers);
    ui->verticalLayout->addWidget(bAddUser);
    ui->verticalLayout->addWidget(bSwitchConnections);
    ui->verticalLayout->addWidget(bImport);
    ui->verticalLayout->addWidget(bSwitches);

    wUsers = new UsersWidget(db, switches, this);
    wAddUser = new AddUserForm(db, switches, this);
    wAllConnections = new AllConnsWidget(db, switches, this);
    wImport = new ImportWidget(db, switches, this);
    wSwitches = new SwitchesWidget(db, this);

    stackedWidget->addWidget(wUsers);
    stackedWidget->addWidget(wAllConnections);
    stackedWidget->addWidget(wAddUser);
    stackedWidget->addWidget(wImport);
    stackedWidget->addWidget(wSwitches);

    connect(bUsers, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wUsers);});
    connect(bAddUser, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wAddUser);});
    connect(bSwitchConnections, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wAllConnections);});
    connect(bImport, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wImport);});
    connect(bSwitches, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wSwitches);});
    // connect(this, &MainWindow::resizeEvent, this, &MainWindow::resizeDocks);//

    connect(wAllConnections,
            &AllConnsWidget::switchDoubleClicked,
            this,
            &MainWindow::handleSwitchDoubleClick);

    setTabOrder({ bUsers, bAddUser, bSwitchConnections, bImport, bSwitches, stackedWidget });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::handleSwitchDoubleClick(DBComms::SwitchPtr sw)
{
    stackedWidget->setCurrentWidget(wSwitches);
    wSwitches->selectSwitch(sw);
}
