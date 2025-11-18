#include "netmetricscalculator.h"
#include <QRandomGenerator>

NetMetricsCalculator::NetMetricsCalculator(QObject *parent) :
    QObject{parent},
    m_Enabled(true),
    m_BandWidthSignalPoint{-1},
    m_LostPacketsSignalPoint{-1.0}
{
    connect(&m_Timer, SIGNAL(timeCompleted()), this, SLOT(prepareData()));
}

/*Подготовка данных о сетевых метриках*/
void NetMetricsCalculator::prepareData()
{
    QRandomGenerator rgBandWidth(QDateTime::currentDateTime().time().msecsSinceStartOfDay());
    QRandomGenerator rgLostPackets(QDateTime::currentDateTime().time().msecsSinceStartOfDay() / 10);
    m_BandWidth = rgBandWidth.bounded(0, 50);
    m_BandWidthSignal = (m_BandWidthSignalPoint >= 0) && (m_BandWidth < m_BandWidthSignalPoint);
    m_LostPackets = rgLostPackets.bounded(5.0);
    m_LostPacketsSignal = (m_LostPacketsSignalPoint >= 0.) && (m_LostPackets >= m_LostPacketsSignalPoint);
    if (m_Enabled) emit netDataReady();
}

/*Запуск сбора данных*/
void NetMetricsCalculator::start()
{
    m_Enabled = true;
    m_Timer.start(); //запуск вызовов prepareData через m_Timer.timeCompleted()
}

/*Останов сбора данных*/
void NetMetricsCalculator::stop()
{
    m_Timer.stop();  //останов вызовов prepareData через m_Timer.timeCompleted()
}

