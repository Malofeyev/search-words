#include <utils/database_util.h>
#include <utils/string_util.h>

#include <QtConcurrent/QtConcurrent>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFuture>
#include <QRegularExpression>
#include <QSet>
#include <QSettings>
#include <QTextStream>
#include <QThreadPool>

using utils::database_util::FileRelevance;

FileRelevance CountWords(QString file_path)
{
    QFile file(file_path);
    QMap<QString, int> result;
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QStringList words = utils::string_util::NormalizeWords(in);
        for (const auto& word : words) {
            result[word]++;
        }
    }
    return {file_path, result};
}

int main()
{

    QSettings settings("settings.ini", QSettings::IniFormat);
    QString path_prefix = settings.value("Indexing/path").toString();

    if (path_prefix.isEmpty()) {
        QTextStream out(stderr);
        out << "Couldn't find out a value by that key: Indexing/path";
        return 0;
    }

    QDir dir(path_prefix);
    if (!dir.exists()) {
        QTextStream out(stderr);
        out << QString("\"%1\" is not a directory").arg(path_prefix);
        return 0;
    }

    QString unparsed_extensions = settings.value("Indexing/extensions").toString();

    if (unparsed_extensions.contains(QRegularExpression("\\s"))) {
        QTextStream out(stderr);
        out << "Extentions couldn't contain whitespaces";
        return 0;
    }

    QStringList extensions = (unparsed_extensions.isEmpty()?QStringList():unparsed_extensions.split(","));
    extensions.replaceInStrings(QRegExp("^"), "*.");
    if (extensions.empty()) {
        QTextStream out(stdout);
        out << "Warning: Empty list of extensions. The program will process all files for the assigned path";
    }

    QDir::Filters filters = {
        QDir::Files, QDir::NoSymLinks, QDir::NoDotAndDotDot, QDir::Readable, QDir::CaseSensitive
    };

    QString host = settings.value("Database/host").toString();
    int port = settings.value("Database/port").toInt();
    QString database = settings.value("Database/database").toString();
    QString user = settings.value("Database/user").toString();

    QString password = settings.value("Database/password").toString();


    utils::database_util::FileIndexingWriter writer(host, port, database, user, password);

    if (!writer.IsOpen()) {
        QTextStream out(stderr);
        out << "Couldn't open the database: " << writer.LastError().text();
        return 0;
    }

    writer.InitializeDB();

    QThreadPool pool;
    constexpr int MAX_COUNT = 4;
    pool.setMaxThreadCount(MAX_COUNT);
    QList<QFuture<FileRelevance>> futures;

    QDirIterator it(path_prefix, extensions,  filters, QDirIterator::Subdirectories);

    while (it.hasNext() || !futures.empty()) {
        int unused_threads_count = 2 * pool.maxThreadCount();
        while (it.hasNext() && unused_threads_count > 0) {
            unused_threads_count--;
            it.next();
            QFileInfo info = it.fileInfo();
            futures.append(QtConcurrent::run(&pool, CountWords, info.absoluteFilePath()));
        }
        QList<FileRelevance> results;
        for (auto future_it = futures.begin(); future_it != futures.end();) {
            if (future_it->isFinished()) {
                results.append(future_it->result());
                future_it = futures.erase(future_it);
            } else {
                future_it++;
            }
        }
        QSet<QString> words;
        QList<QString> documents;
        for (const auto& relevance : results) {
            documents.append(relevance.path);
            for (auto key_it = relevance.word_counts.keyBegin(); key_it != relevance.word_counts.keyEnd(); key_it++) {
                words.insert(*key_it);
            }
        }
        if (!documents.empty()) {
            writer.AddDocuments(documents);
        }
        if (!words.empty()) {
            writer.AddWords(words);
            writer.AddRelevances(results);
        }

    }

    return 0;
}
