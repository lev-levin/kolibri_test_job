#ifndef DIALOGNETMETRICSCLASS_H
#define DIALOGNETMETRICSCLASS_H

#include "dialogabstractclass.h"

class DialogNetMetricsClass : public DialogAbstractClass
{
public:
    DialogNetMetricsClass();
    DialogNetMetricsClass(const DialogAbstractClass& Other);
protected:
    /*Тип обслуживаемого запроса*/
    Enum_RequestType abstRequestType() const override { return reqNetMetrics; }
public:
    /*Установка значения пропускной способности сети*/
    void setBandWidth(int Value);
    /*Чтение пропускной способности сети*/
    int bandWidth() const;
    /*Установка признака критического снижения пропускной способности сети*/
    void setBandWidthSignal(bool Value);
    /*Чтение признака критического снижения пропускной способности сети*/
    bool bandWidthSignal() const;
    /*Установка значения потерянных пакетов*/
    void setLostPackets(double Value);
    /*Чтение значения потерянных пакетов*/
    double lostPackets() const;
    /*Установка признака критического увеличения количества потерянных пакетов*/
    void setLostPacketsSignal(bool Value);
    /*Чтение признака критического увеличения количества потерянных пакетов*/
    bool lostPacketsSignal() const;
};

#endif // DIALOGNETMETRICSCLASS_H
