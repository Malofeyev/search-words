#pragma once


const char* relevance_table = "SELECT path, word, count "
                                        "FROM Words JOIN Relevances ON Words.id = word_id "
                                        "JOIN Documents ON Documents.id = document_id "
                                        "ORDER BY path, count DESC";

const char* relevance_by_words_template = "SELECT path, SUM(count) AS relevance "
                                                    "FROM Relevances JOIN Words ON word_id = Words.id "
                                                    "JOIN Documents ON document_id = Documents.id "
                                                    "WHERE word IN (%1) "
                                                    "GROUP BY path ORDER BY relevance DESC";


const char* creating_tables = "CREATE TABLE IF NOT EXISTS Words ("
                                        "id SERIAL PRIMARY KEY,"
                                        "word VARCHAR(100) UNIQUE NOT NULL);"
                                        "CREATE TABLE IF NOT EXISTS Documents ("
                                        "id SERIAL PRIMARY KEY,"
                                        "path VARCHAR(100) UNIQUE NOT NULL);"
                                        "CREATE TABLE IF NOT EXISTS Relevances ("
                                        "word_id INT REFERENCES Words ON DELETE CASCADE,"
                                        "document_id INT REFERENCES Documents ON DELETE CASCADE,"
                                        "count INT NOT NULL,"
                                        "PRIMARY KEY(word_id, document_id));";

const char* inserting_words_template = "INSERT INTO Words (word) VALUES %1 ON CONFLICT DO NOTHING";

const char* inserting_documents_template = "INSERT INTO Documents (path) VALUES %1";


const char* inserting_relevances_template = "INSERT INTO Relevances (word_id, document_id, count) "
                                                        "SELECT Words.id, Documents.id, count::INTEGER "
                                                        "FROM (VALUES %1) AS Rels(word, document, count) "
                                                        "JOIN Words ON Rels.word = Words.word "
                                                        "JOIN Documents ON Rels.document = Documents.path";
