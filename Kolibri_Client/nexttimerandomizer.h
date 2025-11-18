#ifndef NEXTTIMERANDOMIZER_H
#define NEXTTIMERANDOMIZER_H

#include <QObject>
#include <QDateTime>
#include <QTimer>

class NextTimeRandomizer : public QObject
{
    Q_OBJECT
public:
    NextTimeRandomizer(QObject* parent = nullptr);
private:
    QDateTime m_LastTime;                        //время начала отсчета до истечения интервала
    uint m_Interval;                             //величина отсчитываемого интервала
    uint m_IntervalMin;                          //минимально допустимое значение отсчитываемого интервала
    uint m_IntervalMax;                          //максимально допустимое значение отсчитываемого интервала
    QTimer m_Timer;                              //таймер, контролирующий истечение интервала
    /*Вычисление отсчитываемого интервала времени*/
    uint calculateTimeInterval();
private slots:
    /*Проверка на истечение интервала времени*/
    void checkInterval();
public:
    /*Установка ограничений на отсчитываемый интервал времени (в мсек)*/
    void setTimeLimits(uint MSecsMin, uint MSecsMax);
    /*Запуск отсчета интервалов времени*/
    void start();
    /*Останов отсчетов интервалов времени*/
    void stop();
signals:
    void timeCompleted();
};

#endif // NEXTTIMERANDOMIZER_H
