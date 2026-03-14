#ifndef STREETCOMBOBOX_H
#define STREETCOMBOBOX_H

#include <QComboBox>

class StreetComboBox : public QComboBox
{
    Q_OBJECT
public:
    StreetComboBox(QWidget* parent, QStringList completions);
    void keyPressEvent(QKeyEvent*);
};

#endif // STREETCOMBOBOX_H
