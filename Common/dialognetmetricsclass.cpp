#include "dialognetmetricsclass.h"

DialogNetMetricsClass::DialogNetMetricsClass() :
    DialogAbstractClass()
{
}

DialogNetMetricsClass::DialogNetMetricsClass(const DialogAbstractClass& Other) :
    DialogAbstractClass(Other)
{
}

/*Установка значения пропускной способности сети*/
void DialogNetMetricsClass::setBandWidth(int Value)
{
    setParameter("netmetrics.bandwidth", QVariant(Value));
}

/*Чтение пропускной способности сети*/
int DialogNetMetricsClass::bandWidth() const
{
    return getParameter("netmetrics.bandwidth").toInt();
}

/*Установка признака критического снижения пропускной способности сети*/
void DialogNetMetricsClass::setBandWidthSignal(bool Value)
{
    setParameter("netmetrics.bandwidth.signal", QVariant((Value) ? "true" : "false"));
}

/*Чтение признака критического снижения пропускной способности сети*/
bool DialogNetMetricsClass::bandWidthSignal() const
{
    return getParameter("netmetrics.bandwidth.signal").toString() == "true";
}

/*Установка значения потерянных пакетов*/
void DialogNetMetricsClass::setLostPackets(double Value)
{
    setParameter("netmetrics.lostpackets", QVariant(Value));
}

/*Чтение значения потерянных пакетов*/
double DialogNetMetricsClass::lostPackets() const
{
    return getParameter("netmetrics.lostpackets").toDouble();
}

/*Установка признака критического увеличения количества потерянных пакетов*/
void DialogNetMetricsClass::setLostPacketsSignal(bool Value)
{
    setParameter("netmetrics.lostpackets.signal", QVariant((Value) ? "true" : "false"));
}

/*Чтение признака критического увеличения количества потерянных пакетов*/
bool DialogNetMetricsClass::lostPacketsSignal() const
{
    return getParameter("netmetrics.lostpackets.signal").toString() == "true";
}
