#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <utils/string_util.h>

#include <QDebug>
#include <QSqlError>
#include <QTextStream>
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent, QString host, int port, QString database, QString user, QString password)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , reader(this, host, port, database, user, password)
    , relevance_model(new QSqlQueryModel(this))
    , word_model(new QSqlQueryModel(this))
{
    ui->setupUi(this);

    ui->relevance_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->word_count_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->tabWidget->setTabText(0, "поисковик");
    ui->tabWidget->setTabText(1, "сводная таблица");

    ui->gb_table->setTitle("Результат поиска:");
    ui->relevance_view->setModel(relevance_model);

    ui->l_total_count->setText("");

    ui->gb_words->setTitle("Искомые слова:");
    ui->list_words->setEditTriggers(QAbstractItemView::NoEditTriggers);

    ui->gb_input->setTitle("Ввод запроса:");
    ui->le_input->setPlaceholderText("Введите искомые слова");
    ui->pb_search->setText("Поиск");
    ui->pb_search->setEnabled(false);

    PrintRelevanceTable();

    ui->pb_update_relavance->setText("Обновить");

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_le_input_returnPressed()
{
    PrintRelevanceGroup();
}

void MainWindow::on_pb_search_clicked()
{
    PrintRelevanceGroup();
}

void MainWindow::PrintRelevanceGroup()
{
    QString words = ui->le_input->text();
    if (words.size() == 0) {
        return;
    }
    QTextStream stream(&words, QIODevice::ReadOnly);
    QStringList normalized_words = utils::string_util::NormalizeWords(stream);
    ui->list_words->clear();
    ui->list_words->addItems(normalized_words);

    QSqlQuery query = reader.GetRangeByWords(normalized_words);

    ui->l_total_count->setText(QString("Всего документов: %1").arg(query.size()));
    reader.SetQueryToModel(query, relevance_model, {"Документ", "Количество совпадений"});

    ui->relevance_view->setModel(relevance_model);
}

void MainWindow::PrintRelevanceTable()
{
    QSqlQuery query = reader.GetRelevance();
    reader.SetQueryToModel(query, word_model, {"Документ", "Слово", "Количество"});
    ui->word_count_view->setModel(word_model);
}

void MainWindow::on_le_input_textChanged(const QString &new_text)
{
    ui->pb_search->setEnabled(new_text.size() > 0);
}

void MainWindow::on_pb_update_relavance_clicked()
{
    PrintRelevanceTable();
}
