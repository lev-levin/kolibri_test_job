#include "dialogauthclass.h"

DialogAuthClass::DialogAuthClass() :
    DialogAbstractClass()
{
}

DialogAuthClass::DialogAuthClass(const DialogAbstractClass& Other) :
    DialogAbstractClass(Other)
{
}

/*Установка разрешения доступа*/
void DialogAuthClass::setAccess(bool Granted)
{
    setParameter("access", QVariant((Granted) ? "true" : "false"));
}

/*Проверка разрешения доступа*/
bool DialogAuthClass::accessGranted() const
{
    return getParameter("access").toString() == "true";
}
