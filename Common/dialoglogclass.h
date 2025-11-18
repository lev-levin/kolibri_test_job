#ifndef DIALOGLOGCLASS_H
#define DIALOGLOGCLASS_H

#include "dialogabstractclass.h"

class DialogLogClass : public DialogAbstractClass
{
public:
    DialogLogClass();
    DialogLogClass(const DialogAbstractClass& Other);
private:
    /*Наименование параметра содержащего строку с заданным индексом*/
    QString jsonParamName(int Index) const;
protected:
    /*Тип обслуживаемого запроса*/
    Enum_RequestType abstRequestType() const override { return reqLog; }
public:
    /*Установка количества передаваемых строк лога*/
    void setCount(int Count);
    /*Чтение количества передаваемых строк лога*/
    int count() const;
    /*Установка размещаемого в логе текста*/
    void setLogMessage(int Index, const QString& Msg);
    /*Чтение размещаемого в логе текста*/
    QString logMessage(int Index) const;
};

#endif // DIALOGLOGCLASS_H
