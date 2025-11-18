#ifndef DIALOGACTIVITYCLASS_H
#define DIALOGACTIVITYCLASS_H

#include "dialogabstractclass.h"

class DialogActivityClass : public DialogAbstractClass
{
public:
    DialogActivityClass();
    DialogActivityClass(const DialogAbstractClass& Other);
protected:
    /*Тип обслуживаемого запроса*/
    Enum_RequestType abstRequestType() const override { return reqActivity; }
public:
    /*Установка активности клиента*/
    void setActivity(bool IsActive);
    /*Проверка активности клиента*/
    bool checkActivity() const;
};

#endif // DIALOGACTIVITYCLASS_H
