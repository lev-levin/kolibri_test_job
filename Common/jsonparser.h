#ifndef JSONPARSER_H
#define JSONPARSER_H

#include <QObject>
#include <QByteArray>
#include <QString>

class JsonParser : public QObject
{
    Q_OBJECT
public:
    explicit JsonParser(QObject *parent = nullptr);
private:
    /*Режимы работы с нераспознанными данными*/
    enum Enum_DataMode {
        dmFindOpen,                              //режим поиска открывающей скобки
        dmFindClose,                             //режим поиска закрывающей скобки
        dmEOData                                 //достигнут конец входных данных
    };
private:
    QString m_UnparsedString;                    //нераспознанная часть входных данных
    Enum_DataMode m_Mode;                        //текущий режим работы
public:
    /*Обработка входных данных*/
    void processInputData(const QByteArray& InputData);
signals:
    /*Извещение об обнаружении JSON-документа*/
    void jsonFound(const QByteArray& JsonData);
};

#endif // JSONPARSER_H
