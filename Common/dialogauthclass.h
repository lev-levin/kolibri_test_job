#ifndef DIALOGAUTHCLASS_H
#define DIALOGAUTHCLASS_H

#include "dialogabstractclass.h"

class DialogAuthClass : public DialogAbstractClass
{
public:
    DialogAuthClass();
    DialogAuthClass(const DialogAbstractClass& Other);
protected:
    /*Тип обслуживаемого запроса*/
    Enum_RequestType abstRequestType() const override { return reqAuth; }
public:
    /*Установка разрешения доступа*/
    void setAccess(bool Granted);
    /*Проверка разрешения доступа*/
    bool accessGranted() const;
};

#endif // DIALOGAUTHCLASS_H
