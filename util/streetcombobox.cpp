#include "streetcombobox.h"
#include <QCompleter>
#include <QKeyEvent>

StreetComboBox::StreetComboBox(QWidget* parent, QStringList completions)
    : QComboBox(parent) {
    addItems(completions);
    setEditable(true);

    completer()->setFilterMode(Qt::MatchContains);
    completer()->setCaseSensitivity(Qt::CaseInsensitive);
}

void StreetComboBox::keyPressEvent(QKeyEvent* e) {
    const auto& completion = completer()->currentCompletion();
    if (completion.size() > 0) {
        if (e->key() == Qt::Key_Tab || e->key() == Qt::Key_Right)
            setCurrentIndex(findText(completion));
    }
    QComboBox::keyPressEvent(e);
}
