#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "adduserform.h"
#include <QLayout>
#include <QStackedWidget>
#include <QStackedLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    db = new DBComms("db.sqlite", this);

    stackedWidget = ui->stackedWidget;

    aConnections = new QAction(tr("Open Connections Table"));
    aAddUser = new QAction(tr("Add user && connect"));
    bAddUser = new QPushButton(aAddUser->text(), this);
    bUsers = new QPushButton(aConnections->text(), this);

    ui->verticalLayout->addWidget(bAddUser);
    ui->verticalLayout->addWidget(bUsers);
    connect(bAddUser, &QPushButton::toggled, aAddUser, &QAction::trigger);
    connect(bUsers, &QPushButton::toggled, aConnections, &QAction::trigger);

    wAddUser = new AddUserForm(db, this);
    wAllConnections = new AllConnsWidget(db, this);
    stackedWidget->addWidget(wAddUser);
    stackedWidget->addWidget(wAllConnections);

    connect(bAddUser, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wAddUser);});
    connect(bUsers, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wAllConnections);});
}

MainWindow::~MainWindow()
{
    delete ui;
}
