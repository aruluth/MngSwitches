#include "allconnswidget.h"

#include <QPushButton>
#include <QTableView>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMenu>
// #include "mainwindow.h"
#include "switchconnstablemodel.h"
#include "util/addnewuserdialog.h"

AllConnsWidget::AllConnsWidget(
    DBComms* db,
    QWidget *parent)
    : QWidget{parent}
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    vlayout = new QVBoxLayout(this);
    // vlayout->addWidget(new QPushButton("oh noes", this));

    foreach(const auto& sw, db->getSwitchTypes()) {
        auto label = new QLabel(sw.model, this);
        auto tableView = new QTableView(this);
        auto model = new SwitchConnsTableModel(sw, db);

        tableView->setModel(model);
        tableView->resizeColumnsToContents();
        vlayout->addWidget(label);
        vlayout->addWidget(tableView);
        tableView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        tableView->setContextMenuPolicy(Qt::CustomContextMenu);

        connect(tableView, &QTableView::customContextMenuRequested,
                this, [=, this](QPoint pt) {
            auto index = tableView->indexAt(pt);
            auto menu = new QMenu(this);

            auto isBrokenAlready =
                model->data(
                    index, Qt::BackgroundRole).isValid();
            auto aMarkBroken = new QAction(
                isBrokenAlready ? tr("Mark fixed") : tr("Mark broken"),
                menu);
            connect(aMarkBroken,
                    &QAction::triggered,
                    model,
                    [=]{model->breakPort(index);});
            menu->addAction(aMarkBroken);

            auto userInCell = model->data(index);
            if (userInCell.isValid()) {
                auto aDisconnect = new QAction(
                    tr("Disconnect user"),
                    menu);
                connect(aDisconnect,
                        &QAction::triggered,
                        model,
                        [=]{model->disconnectUser(index);});
                menu->addAction(aDisconnect);
            }
            menu->exec(tableView->mapToGlobal(pt));
        });

        connect(tableView, &QTableView::doubleClicked,
                this, [=, this](QModelIndex p){
            // auto ind = tableView->indexAt(p);
            auto userInCell = model->data(p);
            if (!userInCell.isValid())
                return;
            auto dialog = new AddNewUserDialog(db, this);
        });

        // connect(tableView->verticalHeader(), &QHeaderView::doubleClicked, this, );


        connect(tableView, &QTableView::clicked,
                this, [=](const QModelIndex& ind){
            auto data = model->data(ind);
            if (!data.isValid()) return;
            qDebug() << data << " clicked;";
        });
    }
    setLayout(vlayout);

}
