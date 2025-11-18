#ifndef DEVSTATUSCALCULATOR_H
#define DEVSTATUSCALCULATOR_H

#include <QObject>
#include <nexttimerandomizer.h>

class DevStatusCalculator : public QObject
{
    Q_OBJECT
public:
    explicit DevStatusCalculator(QObject *parent = nullptr);
private:
    bool m_Enabled;                              //разрешение на передачу вычисляемых данных
    NextTimeRandomizer m_Timer;                  //счетчик времени до формирования очередной порции сведений
    int m_CpuUsage;                              //процент использования ЦПУ
    int m_CpuUsageSignalPoint;                   //сигнальное значение для процента использования ЦПУ
    bool m_CpuUsageSignal;                       //признак критического увеличения процента использования ЦПУ
    double m_MemoryUsage;                        //процент использования памяти
    double m_MemoryUsageSignalPoint;             //сигнальное значение для процента использования памяти
    bool m_MemoryUsageSignal;                    //признак критического увеличения процента использования памяти
private slots:
    /*Подготовка данных о системе*/
    void prepareData();
public:
    /*Запуск сбора данных*/
    void start();
    /*Останов сбора данных*/
    void stop();
    /*Установка разрешения на передачу вычисляемых данных*/
    void setEnabled(bool IsEnabled) { m_Enabled = IsEnabled; }
    /*Установка сигнального значения для процента использования ЦПУ*/
    void setCpuUsageSignalPoint(int SignalPoint) { m_CpuUsageSignalPoint = SignalPoint; }
    /*Установка сигнального значения для процента использования памяти*/
    void setMemoryUsageSignalPoint(int SignalPoint) { m_MemoryUsageSignalPoint = SignalPoint; }
    /*Чтение процента использования ЦПУ*/
    int cpuUsage() const { return m_CpuUsage; }
    /*Чтение признака критического увеличения процента использования ЦПУ*/
    bool cpuUsageSignal() const { return m_CpuUsageSignal; }
    /*Чтение процента использования памяти*/
    int memoryUsage() const { return m_MemoryUsage; }
    /*Чтение признака критического увеличения процента использования памяти*/
    bool memoryUsageSignal() const { return m_MemoryUsageSignal; }
signals:
    /*Извещение о завершении подготовки данных*/
    void devDataReady();
};

#endif // DEVSTATUSCALCULATOR_H
