#include "string_util.h"

namespace utils
{
    namespace string_util
    {

        QString RepeatWithSeparator(const QString& str, const QString& separator, int count)
        {
            if (count == 0) {
                return {};
            }
            QString res;
            for (int i = 0; i + 1 < count; i++) {
                res += str + separator;
            }
            return res + str;
        }

        QStringList NormalizeWords(QTextStream& stream)
        {
            QStringList result;
            bool is_word_processing = false;
            QChar cur;
            QString word;
            while (!stream.atEnd()) {
                stream >> cur;
                bool white_card = cur.isLetterOrNumber();
                if (white_card) {
                    word += cur;
                }

                if (!white_card && is_word_processing) {
                    result << word.toLower();
                    word = "";
                }

                is_word_processing = white_card;

            }
            if (is_word_processing) {
                result << word.toLower();
            }
            return result;
        }
    } // namespace string_util
} // namespace utils
