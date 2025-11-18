#include "devstatuscalculator.h"
#include <QRandomGenerator>

DevStatusCalculator::DevStatusCalculator(QObject *parent) :
    QObject{parent},
    m_Enabled(true),
    m_CpuUsageSignalPoint{-1},
    m_MemoryUsageSignalPoint{-1.0}
{
    connect(&m_Timer, SIGNAL(timeCompleted()), this, SLOT(prepareData()));
}

/*Подготовка данных о системе*/
void DevStatusCalculator::prepareData()
{
    QRandomGenerator rgCpuUsage(QDateTime::currentDateTime().time().msecsSinceStartOfDay());
    QRandomGenerator rgMemoryUsage(QDateTime::currentDateTime().time().msecsSinceStartOfDay() / 10);
    m_CpuUsage = rgCpuUsage.bounded(0, 101);
    m_CpuUsageSignal = (m_CpuUsageSignalPoint >= 0) && (m_CpuUsage > m_CpuUsageSignalPoint);
    m_MemoryUsage = rgMemoryUsage.bounded(0, 101);
    m_MemoryUsageSignal = (m_MemoryUsageSignalPoint >= 0) && (m_MemoryUsage > m_MemoryUsageSignalPoint);
    if (m_Enabled) emit devDataReady();
}

/*Запуск сбора данных*/
void DevStatusCalculator::start()
{
    m_Enabled = true;
    m_Timer.start(); //запуск вызовов prepareData через m_Timer.timeCompleted()
}

/*Останов сбора данных*/
void DevStatusCalculator::stop()
{
    m_Timer.stop();  //останов вызовов prepareData через m_Timer.timeCompleted()
}
