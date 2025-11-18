//************************************************************
// Трассировка работы клиента в окне терминала
//************************************************************

#ifndef SCREENLOGGER_H_
#define SCREENLOGGER_H_

#include <QObject>

class ScreenLogger : public QObject
{
    Q_OBJECT
public:
    explicit ScreenLogger(QObject *parent = nullptr);
public slots:
    /*Вывод заданного сообщения в окно терминала*/
    void echo(const QString& Message) const;
signals:
};

#endif // SCREENLOGGER_H_
