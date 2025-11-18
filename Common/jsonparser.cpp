#include "jsonparser.h"

JsonParser::JsonParser(QObject *parent) :
    QObject{parent},
    m_Mode{dmFindOpen}
{
}

/*Обработка входных данных*/
void JsonParser::processInputData(const QByteArray& InputData)
{
    int startPos = m_UnparsedString.size();
    m_UnparsedString = m_UnparsedString + QString::fromUtf8(InputData);
    bool processing = true;
    while (processing) {
        switch (m_Mode) {
            case dmFindOpen: {
                int openBracketPos = m_UnparsedString.indexOf('{', startPos);
                if (openBracketPos == -1) {
                    m_UnparsedString.clear();
                    processing = false;
                }
                else {
                    m_UnparsedString = m_UnparsedString.right(m_UnparsedString.size() - openBracketPos);
                    startPos = 0;
                    m_Mode = dmFindClose;
                }
                break;
            }
            case dmFindClose: {
                int closeBracketPos = m_UnparsedString.indexOf('}', startPos);
                if (closeBracketPos == -1) processing = false;
                else {
                    QString foundJsonDocument = m_UnparsedString.left(closeBracketPos + 1);
                    emit jsonFound(foundJsonDocument.toUtf8());
                    m_UnparsedString = m_UnparsedString.right(m_UnparsedString.size() - closeBracketPos);
                    startPos = 0;
                    m_Mode = dmFindOpen;
                }
                break;
            }
            default: {
                startPos = 0;
                m_Mode = dmFindOpen;
            };
        }
    }
}
