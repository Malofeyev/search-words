#include "database_util.h"

#include <utils/string_util.h>
#include <utils/query_consts.h>

#include <QMessageBox>

#include <algorithm>
#include <numeric>

namespace utils
{
    namespace database_util
    {

        // FileIndexingReader
        // FileIndexingWriter


        QSqlDatabase CreateConnection(QString host, int port, QString db_name, QString user, QString password)
        {
            QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
            db.setHostName(std::move(host));
            db.setPort(port);
            db.setDatabaseName(std::move(db_name));
            db.setUserName(std::move(user));
            db.setPassword(std::move(password));
            return db;
        }

        // FileIndexingReader
        FileIndexingReader::FileIndexingReader(QWidget* message_parent, QString host, int port, QString db_name, QString user, QString password)
            : message_parent(message_parent)
            , db(CreateConnection(std::move(host), port, std::move(db_name), std::move(user), std::move(password)))
        {
            db.setConnectOptions("options='-c default_transaction_read_only=on'");
            db.open();
        }

        QSqlQuery FileIndexingReader::GetRangeByWords(const QStringList& words)
        {
            Q_ASSERT(!words.empty());

            QString str_stmt = QString(relevance_by_words_template)
                    .arg(string_util::RepeatWithSeparator("?", ", ", words.size()));
            QSqlQuery query(db);
            if (!query.prepare(str_stmt)) {
                QMessageBox::critical(message_parent, "Ошибка подготовки запроса", "Ошибка при выполнении подготовки запроса по поиску слов");
                return query;
            }
            int i = 0;
            for (const auto& word : words) {
                query.bindValue(i, word);
                i++;
            }

            if (!query.exec()) {
                QMessageBox::critical(message_parent, "Ошибка выполнения запроса", "Ошибка при выполнении запроса по поиску слов");
            }
            return query;

        }

        QSqlQuery FileIndexingReader::GetRelevance()
        {
            QSqlQuery query;
            if (!query.exec(QString(relevance_table))) {
                QMessageBox::critical(message_parent, "Ошибка выполнения запроса", "Ошибка при выполнении запроса вывода общей таблицы");
            }
            return query;
        }

        void FileIndexingReader::SetQueryToModel(QSqlQuery& query, QSqlQueryModel* model, QStringList header)
        {
            model->setQuery(query);
            int i = 0;
            for (const auto& name : header) {
                model->setHeaderData(i, Qt::Horizontal, name);
                i++;
            }
        }

        // FileIndexingWriter
        FileIndexingWriter::FileIndexingWriter(QString host, int port, QString db_name, QString user, QString password)
            :db(CreateConnection(std::move(host), port, std::move(db_name), std::move(user), std::move(password)))
        {
            db.open();
        }

        bool FileIndexingWriter::IsOpen() const
        {
            return db.isOpen();
        }

        QSqlError FileIndexingWriter::LastError() const
        {
            return db.lastError();
        }

        QSqlQuery FileIndexingWriter::InitializeDB()
        {
            return db.exec(creating_tables);
        }

        QSqlQuery FileIndexingWriter::AddWords(const QSet<QString>& words)
        {
            Q_ASSERT(!words.empty());

            QString rows = utils::string_util::RepeatWithSeparator("(?)", ", ", words.size());
            QString str_stmt = QString(inserting_words_template).arg(rows);
            QSqlQuery query(db);
            if (!query.prepare(str_stmt)) {
                return query;
            }
            int i = 0;
            for (const auto& word : words) {
                query.bindValue(i, word);
                i++;
            }
            query.exec();
            return query;
        }

        QSqlQuery FileIndexingWriter::AddDocuments(const QList<QString>& documents)
        {
            Q_ASSERT(!documents.empty());

            QString rows = utils::string_util::RepeatWithSeparator("(?)", ", ", documents.size());
            QString str_stmt = QString(inserting_documents_template).arg(rows);
            QSqlQuery query(db);
            if (!query.prepare(str_stmt)) {
                return query;
            }
            int i = 0;
            for (const auto& document : documents) {
                query.bindValue(i, document);
                i++;
            }
            query.exec();
            return query;
        }

        QSqlQuery FileIndexingWriter::AddRelevances(const QList<FileRelevance>& relevances)
        {
            Q_ASSERT(std::find_if(relevances.cbegin(), relevances.cend(),
                             [](const auto& relevance) { return relevance.word_counts.size() > 0; }) != relevances.cend());

            int count = std::transform_reduce(relevances.cbegin(), relevances.cend(), 0, std::plus<>(),
                                              [](const auto& relevance) { return relevance.word_counts.size(); });
            QString rows = utils::string_util::RepeatWithSeparator("(?, ?, ?)", ", ", count);

            QString str_stmt = QString(inserting_relevances_template).arg(rows);

            QSqlQuery query(db);
            if (!query.prepare(str_stmt)) {
                return query;
            }

            int i = 0;
            for (const auto& relevance : relevances) {
                const auto& map = relevance.word_counts;
                for (auto it = map.cbegin(); it != map.cend(); it++) {
                    query.bindValue(i, it.key());
                    query.bindValue(i + 1, relevance.path);
                    query.bindValue(i + 2, it.value());
                    i += 3;
                }
            }
            query.exec();
            return query;
        }


    } // namespace database_util
} // namespace utils
