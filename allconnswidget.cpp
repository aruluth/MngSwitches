#include "allconnswidget.h"

#include <QPushButton>
#include <QVBoxLayout>

AllConnsWidget::AllConnsWidget(
    DBComms* db,
    QWidget *parent)
    : QWidget{parent}
{
    vlayout = new QVBoxLayout(this);
    vlayout->addWidget(new QPushButton("oh noes", this));
    setLayout(vlayout);

}
