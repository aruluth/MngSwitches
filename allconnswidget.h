#ifndef ALLCONNSWIDGET_H
#define ALLCONNSWIDGET_H

#include "dbcomms.h"

#include <QVBoxLayout>
#include <QWidget>

class AllConnsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AllConnsWidget(
        DBComms* db,
        QWidget *parent = nullptr);

signals:
private:
    QVBoxLayout *vlayout;
};

#endif // ALLCONNSWIDGET_H
