#pragma once

#include <QString>
#include <QStringList>
#include <QTextStream>

namespace utils {
    namespace string_util {

        QString RepeatWithSeparator(const QString& str, const QString& separator, int count);

        QStringList NormalizeWords(QTextStream& stream);

    } // namespace string_util
} // namespace utils
