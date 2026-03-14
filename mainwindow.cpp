#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "adduserform.h"
#include "importwidget.h"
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

    stackedWidget = ui->stackedWidget;

    bAddUser = new QPushButton(tr("Add user && connect"), this);
    bSwitchConnections = new QPushButton(tr("Open Connections Table"), this);
    bImport = new QPushButton(tr("Import ARP table from switch"), this);

    ui->verticalLayout->addWidget(bAddUser);
    ui->verticalLayout->addWidget(bSwitchConnections);
    ui->verticalLayout->addWidget(bImport);

    wAddUser = new AddUserForm(db, this);
    wAllConnections = new AllConnsWidget(db, this);
    wImport = new ImportWidget(db, this);

    stackedWidget->addWidget(wAllConnections);
    stackedWidget->addWidget(wAddUser);
    stackedWidget->addWidget(wImport);

    connect(bAddUser, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wAddUser);});
    connect(bSwitchConnections, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wAllConnections);});
    connect(bImport, &QPushButton::clicked, this,
            [&]{stackedWidget->setCurrentWidget(wImport);});

    // connect(this, &MainWindow::resizeEvent, this, &MainWindow::resizeDocks);//
}

MainWindow::~MainWindow()
{
    delete ui;
}
