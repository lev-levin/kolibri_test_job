#ifndef DIALOGDEVSTATUSCLASS_H
#define DIALOGDEVSTATUSCLASS_H

#include "dialogabstractclass.h"

class DialogDevStatusClass : public DialogAbstractClass
{
public:
    DialogDevStatusClass();
    DialogDevStatusClass(const DialogAbstractClass& Other);
protected:
    /*Тип обслуживаемого запроса*/
    Enum_RequestType abstRequestType() const override { return reqDevStatus; }
public:
    /*Установка процента использования ЦПУ*/
    void setCpuUsage(int Value);
    /*Чтение процента использования ЦПУ*/
    int cpuUsage() const;
    /*Установка признака критического увеличения процента использования ЦПУ*/
    void setCpuUsageSignal(bool Value);
    /*Чтение признака критического увеличения процента использования ЦПУ*/
    bool cpuUsageSignal() const;
    /*Установка процента использования памяти*/
    void setMemoryUsage(int Value);
    /*Чтение процента использования памяти*/
    int memoryUsage() const;
    /*Установка признака критического увеличения процента использования памяти*/
    void setMemoryUsageSignal(bool Value);
    /*Чтение признака критического увеличения процента использования памяти*/
    bool memoryUsageSignal() const;
};

#endif // DIALOGDEVSTATUSCLASS_H
