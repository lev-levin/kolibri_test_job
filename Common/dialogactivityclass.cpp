#include "dialogactivityclass.h"
#include "DWExtraItems/pascal_format_qt.h"

DialogActivityClass::DialogActivityClass() :
    DialogAbstractClass()
{
}

DialogActivityClass::DialogActivityClass(const DialogAbstractClass& Other) :
    DialogAbstractClass(Other)
{
}

/*Установка активности клиента*/
void DialogActivityClass::setActivity(bool IsActive)
{
    setParameter("active", QVariant((IsActive) ? "true" : "false"));
}

/*Проверка активности клиента*/
bool DialogActivityClass::checkActivity() const
{
    return getParameter("active").toString() == "true";
}
