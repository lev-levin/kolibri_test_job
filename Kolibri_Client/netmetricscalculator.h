#ifndef NETMETRICSCALCULATOR_H
#define NETMETRICSCALCULATOR_H

#include <QObject>
#include <nexttimerandomizer.h>

class NetMetricsCalculator : public QObject
{
    Q_OBJECT
public:
    explicit NetMetricsCalculator(QObject *parent = nullptr);
private:
    bool m_Enabled;                              //разрешение на передачу вычисляемых данных
    NextTimeRandomizer m_Timer;                  //счетчик времени до формирования очередной порции сведений
    int m_BandWidth;                             //пропускная способность сети
    int m_BandWidthSignalPoint;                  //сигнальное значение для пропускной способности
    bool m_BandWidthSignal;                      //признак критического снижения пропускной способности
    double m_LostPackets;                        //потерянные пакеты
    double m_LostPacketsSignalPoint;             //сигнальное значение для потерянных пакетов
    bool m_LostPacketsSignal;                    //признак критического увеличения потерянных пакетов
private slots:
    /*Подготовка данных о сетевых метриках*/
    void prepareData();
public:
    /*Запуск сбора данных*/
    void start();
    /*Останов сбора данных*/
    void stop();
    /*Установка разрешения на передачу вычисляемых данных*/
    void setEnabled(bool IsEnabled) { m_Enabled = IsEnabled; }
    /*Установка сигнального значения для пропускной способности*/
    void setBandWidthSignalPoint(int SignalPoint) { m_BandWidthSignalPoint = SignalPoint; }
    /*Установка сигнального значения для потерянных пакетов*/
    void setLostPacketsSignalPoint(double SignalPoint) { m_LostPacketsSignalPoint = SignalPoint; }
    /*Чтение пропускной способности*/
    int bandWidth() const { return m_BandWidth; }
    /*Чтение признака критического снижения пропускной способности*/
    bool bandWidthSignal() const { return m_BandWidthSignal; }
    /*Чтение потерянных пакетов*/
    double lostPackets() const { return m_LostPackets; }
    /*Чтение признака критического увеличения потерянных пакетов*/
    bool lostPacketsSignal() const { return m_LostPacketsSignal; }
signals:
    /*Извещение о завершении подготовки данных*/
    void netDataReady();
};

#endif // NETMETRICSCALCULATOR_H
