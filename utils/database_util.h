#pragma once

#include <QList>
#include <QMap>
#include <QSet>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlError>
#include <QString>
#include <QStringList>
#include <QWidget>

namespace utils
{
    namespace database_util
    {

        struct FileRelevance
        {
            QString path;
            QMap<QString, int> word_counts;
        };

        class FileIndexingReader
        {
        public:
            FileIndexingReader(QWidget* message_parent, QString host, int port, QString db_name, QString user, QString password);

            QSqlQuery GetRangeByWords(const QStringList& words);
            QSqlQuery GetRelevance();
            static void SetQueryToModel(QSqlQuery& query, QSqlQueryModel* model, QStringList header);
        private:
            QSqlDatabase db;
            QWidget* message_parent;

        };

        class FileIndexingWriter
        {
        public:
            FileIndexingWriter(QString host, int port, QString db_name, QString user, QString password);

            bool IsOpen() const;
            QSqlError LastError() const;
            QSqlQuery InitializeDB();
            QSqlQuery AddWords(const QSet<QString>& words);
            QSqlQuery AddDocuments(const QList<QString>& documents);
            QSqlQuery AddRelevances(const QList<FileRelevance>& relevances);
        private:
            QSqlDatabase db;
        };
    } // namespace database_util
} // namespace utils
