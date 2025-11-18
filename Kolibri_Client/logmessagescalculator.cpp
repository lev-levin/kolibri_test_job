#include "logmessagescalculator.h"
#include <QFile>
#include <QTextStream>
#include <QRandomGenerator>

LogMessagesCalculator::LogMessagesCalculator(QObject *parent) :
    QObject{parent},
    m_LogData{&m_LogData1},
    m_LogOut{nullptr}
{
    m_Timer.setTimeLimits(10000, 15000);
    loadSourceStrings();
    connect(&m_Timer, SIGNAL(timeCompleted()), this, SLOT(prepareData()));
}

/*Загрузка записываемых в лог строк из файла-источника*/
void LogMessagesCalculator::loadSourceStrings()
{
    QFile sourceFile("LogRecords.txt");
    sourceFile.open(QIODeviceBase::ReadOnly);
    QTextStream sourceStream(&sourceFile);
    for (QString sourceLine = sourceStream.readLine(); !sourceLine.isNull(); sourceLine = sourceStream.readLine()) {
        m_LogSource.push_back(sourceLine);
    }
}

/*Подготовка данных о записях лога*/
void LogMessagesCalculator::prepareData()
{
    if (m_LogSource.empty()) return;
    /*Вычисляем индекс строки-источника для записи в лог*/
    QRandomGenerator rgSourceIndex(QDateTime::currentDateTime().time().msecsSinceStartOfDay());
    std::size_t srcIndex = rgSourceIndex.bounded(0, (int)m_LogSource.size());
    /*Размещаем в буфере лога строку-источник с вычисленным индексом*/
    m_LogData->push_back(m_LogSource[srcIndex]);
    /*Забираем из буфера лога все непрочитанные строки, и передаем их на сервер*/
    if (m_Enabled && (m_LogData->size() > 0)) {
        /*Передаем на сервер текущий активный буфер лога*/
        m_LogOut = m_LogData;
        /*Заменяем текущий активный буфер лога и готовим его к записи*/
        m_LogData = (m_LogData == &m_LogData1) ? &m_LogData2 : &m_LogData1;
        m_LogData->clear();
        emit logDataReady();
    }
}

/*Запуск сбора данных*/
void LogMessagesCalculator::start()
{
    m_Enabled = true;
    m_Timer.start(); //запуск вызовов prepareData через m_Timer.timeCompleted()
}

/*Останов сбора данных*/
void LogMessagesCalculator::stop()
{
    m_Timer.stop();  //останов вызовов prepareData через m_Timer.timeCompleted()
}

/*Чтение передаваемой в лог строки с заданным индексом*/
QString LogMessagesCalculator::logString(int Index) const
{
    if (m_LogOut == nullptr) return "";
    else if (Index >= m_LogOut->size()) return "";
    else return (*m_LogOut)[Index];
}
