#include "allconnswidget.h"

#include <QPushButton>
#include <QTableView>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QLabel>
// #include "mainwindow.h"
#include "switchconnstablemodel.h"

AllConnsWidget::AllConnsWidget(
    DBComms* db,
    QWidget *parent)
    : QWidget{parent}
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    vlayout = new QVBoxLayout(this);
    // vlayout->addWidget(new QPushButton("oh noes", this));

    foreach(const auto& sw, db->getSwitchTypes()) {
        auto* label = new QLabel(sw, this);
        auto* tableView = new QTableView(this);
        auto* model = new SwitchConnsTableModel(sw, db);

        tableView->setModel(model);
        tableView->resizeColumnsToContents();
        vlayout->addWidget(label);
        vlayout->addWidget(tableView);
        tableView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        connect(tableView, &QTableView::clicked,
                [=](const QModelIndex& ind){
            auto data = model->data(ind);
            if (!data.isValid()) return;
            qDebug() << data << " clicked;";
        });
    }
    setLayout(vlayout);

}
