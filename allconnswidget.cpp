#include "allconnswidget.h"

#include <QPushButton>
#include <QTableView>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMenu>
// #include "mainwindow.h"
#include "switchconnstablemodel.h"

AllConnsWidget::AllConnsWidget(
    DBComms* db,
    SwitchesListModel *swlist,
    QWidget *parent)
    : QWidget{parent}
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    vlayout = new QVBoxLayout(this);
    dialog = new AddNewUserDialog(db, this);
    // vlayout->addWidget(new QPushButton("oh noes", this));

    for (const auto& [id, sw] : db->getSwitchTypes()) {
        auto label = new QLabel(sw->type, this);
        auto tableView = new QTableView(this);
        auto model = new SwitchConnsTableModel(sw, db, tableView);
        qDebug() << model->columnCount(QModelIndex());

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

            auto portStatus = model->getPortStatus(index);
            auto aMarkBroken = new QAction(
                portStatus & DBComms::Broken ?
                    tr("Mark fixed") :
                    tr("Mark broken"),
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
            // qDebug() << p;
            auto userInCell = p.data();
            if (!userInCell.isValid())
                return;
            dialog->presetUserID(userInCell.toInt());
            auto sw = model->headerData(p.row(), Qt::Vertical).toString();
            auto port = model->headerData(p.column(), Qt::Horizontal).toString();
            auto hw = db->getUserHwOnSwitchPort(sw, port);
            dialog->presetUserHw(hw);
            dialog->show();
        });

        // connect(tableView->verticalHeader(), &QHeaderView::doubleClicked, this, );
        connect(tableView->verticalHeader(),
                &QHeaderView::sectionDoubleClicked,
                model,
                &SwitchConnsTableModel::handleSwitchDoubleClicked);

        connect(model,
                &SwitchConnsTableModel::switchDoubleClicked,
                this,
                &AllConnsWidget::switchDoubleClicked);

        connect(tableView, &QTableView::clicked,
                this, [=](const QModelIndex& ind){
            auto data = ind.data();
            if (!data.isValid()) return;
            // qDebug() << data << " clicked;";
        });
    }
    setLayout(vlayout);

}
