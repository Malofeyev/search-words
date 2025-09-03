#include "mainwindow.h"

#include <QApplication>
#include <QSettings>

int main(int argc, char *argv[])
{

    QSettings settings("/home/imalofeev98/projects/qt/search-words/settings.ini", QSettings::IniFormat);
    QString host = settings.value("Database/host").toString();
    int port = settings.value("Database/port").toInt();
    QString database = settings.value("Database/database").toString();
    QString user = settings.value("Database/user").toString();

    QString password = settings.value("Database/password").toString();

    QApplication a(argc, argv);
    MainWindow w(nullptr, host, port, database, user, password);
    w.show();
    return a.exec();

}
