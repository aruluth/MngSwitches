#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "adduserform.h"
#include <QLayout>
#include <QStackedWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // QWidget *widget = new QWidget;
    // setCentralWidget(widget);

    // horizontalLayout = new QHBoxLayout(widget);
    // listWidget = new QListWidget(widget);
    // auto hlwidget = new QWidget;
    // auto vertLayout = new QVBoxLayout(hlwidget);
    // stackedWidget = new QStackedWidget;

    stackedWidget = ui->stackedWidget;

    aUsersWidget = new QAction(tr("Open Users && Hardware table"));
    aAddUser = new QAction(tr("Add user && connect"));
    bAddUser = new QPushButton(aAddUser->text(), this);
    bUsers = new QPushButton(aUsersWidget->text(), this);

    ui->verticalLayout->addWidget(bAddUser);
    ui->verticalLayout->addWidget(bUsers);
    connect(bAddUser, &QPushButton::toggled, aAddUser, &QAction::trigger);
    connect(bUsers, &QPushButton::toggled, aUsersWidget, &QAction::trigger);

    wAddUser = new AddUserForm;
    stackedWidget->addWidget(wAddUser);


    connect(aAddUser, &QAction::triggered, this,
            [&](){stackedWidget->setCurrentWidget(wAddUser);});
    // vertLayout->addWidget(bAddUser);
    // vertLayout->addWidget(bUsers);
    // hlwidget->setLayout(vertLayout);

    // horizontalLayout->addWidget(hlwidget);
    // horizontalLayout->addWidget(stackedWidget);
    // widget->setLayout(horizontalLayout);
}



MainWindow::~MainWindow()
{
    delete ui;
}
