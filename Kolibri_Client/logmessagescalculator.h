#ifndef LOGMESSAGESCALCULATOR_H
#define LOGMESSAGESCALCULATOR_H

#include <QObject>
#include <vector>
#include <nexttimerandomizer.h>

class LogMessagesCalculator : public QObject
{
    Q_OBJECT
public:
    explicit LogMessagesCalculator(QObject *parent = nullptr);
private:
    bool m_Enabled;                              //разрешение на передачу вычисляемых данных
    NextTimeRandomizer m_Timer;                  //счетчик времени до формирования очередной порции сведений
    std::vector<QString> m_LogSource;            //содержимое файла-источника строк, записываемых в лог (std::vector потому что нужен operator[])
    std::vector<QString> m_LogData1;             //первый буфер данных лога (std::vector потому что нужен operator[])
    std::vector<QString> m_LogData2;             //второй буфер данных лога (std::vector потому что нужен operator[])
    std::vector<QString>* m_LogData;             //текущий буфер данных лога
    std::vector<QString>* m_LogOut;              //передаваемый на сервер буфер данных лога
    QString m_LogString;                         //текущая отправляемая на сервер строка лога
    /*Загрузка записываемых в лог строк из файла-источника*/
    void loadSourceStrings();
private slots:
    /*Подготовка данных о записях лога*/
    void prepareData();
public:
    /*Запуск сбора данных*/
    void start();
    /*Останов сбора данных*/
    void stop();
    /*Установка разрешения на передачу вычисляемых данных*/
    void setEnabled(bool IsEnabled) { m_Enabled = IsEnabled; }
    /*Чтение количества передаваемых в лог строк*/
    int logCount() const { return (m_LogOut == nullptr) ? 0 : m_LogOut->size(); }
    /*Чтение передаваемой в лог строки с заданным индексом*/
    QString logString(int Index) const;
signals:
    /*Извещение о завершении подготовки строки для лога*/
    void logDataReady();
};

#endif // LOGMESSAGESCALCULATOR_H
