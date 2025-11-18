#include "dialogdevstatusclass.h"

DialogDevStatusClass::DialogDevStatusClass() :
    DialogAbstractClass()
{
}

DialogDevStatusClass::DialogDevStatusClass(const DialogAbstractClass& Other) :
    DialogAbstractClass(Other)
{
}

/*Установка процента использования ЦПУ*/
void DialogDevStatusClass::setCpuUsage(int Value)
{
    setParameter("devstatus.cpuusage", QVariant(Value));
}

/*Чтение процента использования ЦПУ*/
int DialogDevStatusClass::cpuUsage() const
{
    return getParameter("devstatus.cpuusage").toInt();
}

/*Установка признака критического увеличения процента использования ЦПУ*/
void DialogDevStatusClass::setCpuUsageSignal(bool Value)
{
    setParameter("devstatus.cpuusage.signal", QVariant((Value) ? "true" : "false"));
}

/*Чтение признака критического увеличения процента использования ЦПУ*/
bool DialogDevStatusClass::cpuUsageSignal() const
{
    return getParameter("devstatus.cpuusage.signal").toString() == "true";
}

/*Установка процента использования памяти*/
void DialogDevStatusClass::setMemoryUsage(int Value)
{
    setParameter("devstatus.memoryusage", QVariant(Value));
}

/*Чтение процента использования памяти*/
int DialogDevStatusClass::memoryUsage() const
{
    return getParameter("devstatus.memoryusage").toInt();
}

/*Установка признака критического увеличения процента использования памяти*/
void DialogDevStatusClass::setMemoryUsageSignal(bool Value)
{
    setParameter("devstatus.memoryusage.signal", QVariant((Value) ? "true" : "false"));
}

/*Чтение признака критического увеличения процента использования памяти*/
bool DialogDevStatusClass::memoryUsageSignal() const
{
    return getParameter("devstatus.memoryusage.signal").toString() == "true";
}

