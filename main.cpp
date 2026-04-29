#include "mainwindow.h"

#include <QApplication>
#include <QFile>
#include <QLocale>
#include <QSqlDatabase>
#include <QSqlDriver>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "MngSwitches_" + QLocale(locale).name();
        auto b = translator.load(baseName);
        // qDebug() << translator.filePath();
        if (b) {
            a.installTranslator(&translator);
            break;
        }
    }

    MainWindow w;
    w.show();
    return a.exec();
}
