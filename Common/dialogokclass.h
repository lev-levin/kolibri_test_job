#ifndef DIALOGOKCLASS_H
#define DIALOGOKCLASS_H

#include "dialogabstractclass.h"

class DialogOkClass : public DialogAbstractClass
{
public:
    DialogOkClass();
    DialogOkClass(const DialogAbstractClass& Other);
protected:
    /*Тип обслуживаемого запроса*/
    Enum_RequestType abstRequestType() const override { return reqOK; }
};

#endif // DIALOGOKCLASS_H
