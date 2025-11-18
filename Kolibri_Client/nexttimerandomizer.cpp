#include "nexttimerandomizer.h"
#include <QRandomGenerator>

NextTimeRandomizer::NextTimeRandomizer(QObject* parent) :
    QObject(parent)
{
    setTimeLimits(10, 100);
    m_Timer.setInterval(2);
    m_Timer.setSingleShot(false);
    connect(&m_Timer, SIGNAL(timeout()), this, SLOT(checkInterval()));
}

/*Вычисление отсчитываемого интервала времени*/
uint NextTimeRandomizer::calculateTimeInterval()
{
    QRandomGenerator rg(QDateTime::currentDateTime().time().msecsSinceStartOfDay());
    return rg.bounded(m_IntervalMin, m_IntervalMax);
}

/*Проверка на истечение интервала времени*/
void NextTimeRandomizer::checkInterval()
{
    QDateTime nowTime = QDateTime::currentDateTime();
    if (m_LastTime.msecsTo(nowTime) >= m_Interval) {
        m_LastTime = nowTime;
        m_Interval = calculateTimeInterval();
        emit timeCompleted();
    }
}

/*Установка ограничений на отсчитываемый интервал времени (в мсек)*/
void NextTimeRandomizer::setTimeLimits(uint MSecsMin, uint MSecsMax)
{
    m_IntervalMin = MSecsMin;
    m_IntervalMax = MSecsMax + 1;
}

/*Запуск отсчета интервалов времени*/
void NextTimeRandomizer::start()
{
    m_LastTime = QDateTime::currentDateTime();
    m_Interval = calculateTimeInterval();
    m_Timer.start();
}

/*Останов отсчетов интервалов времени*/
void NextTimeRandomizer::stop()
{
    m_Timer.stop();
}
