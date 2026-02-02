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
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("db.sqlite");
    // db.setConnectOptions("QSQLITE_OPEN_URI=./db.sqlite");

    qDebug() << "db opened? " << db.open();

    MainWindow w;
    w.show();
    return a.exec();
}
