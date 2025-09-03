#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <utils/database_util.h>

#include <QMainWindow>
#include <QStandardItemModel>

#include <QStringList>

#include<QSqlQueryModel>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent, QString host, int port, QString database, QString user, QString password);
    ~MainWindow();


private slots:

    void on_le_input_returnPressed();

    void on_pb_search_clicked();

    void on_le_input_textChanged(const QString &arg1);

    void on_pb_update_relavance_clicked();

private:
    void PrintRelevanceGroup();
    void PrintRelevanceTable();
    Ui::MainWindow *ui;
    QSqlQueryModel* relevance_model;
    QSqlQueryModel* word_model;
    utils::database_util::FileIndexingReader reader;

};
#endif // MAINWINDOW_H
