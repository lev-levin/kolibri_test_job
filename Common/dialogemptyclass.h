#ifndef DIALOGEMPTYCLASS_H
#define DIALOGEMPTYCLASS_H

#include "dialogabstractclass.h"

class DialogEmptyClass : public DialogAbstractClass
{
public:
    DialogEmptyClass();
protected:
    /*Тип обслуживаемого запроса*/
    Enum_RequestType abstRequestType() const override { return reqEmpty; }
public:
    /*Создание диалога, соответствующего полученным данным*/
    DialogAbstractClass* createDialog();
};

#endif // DIALOGEMPTYCLASS_H
