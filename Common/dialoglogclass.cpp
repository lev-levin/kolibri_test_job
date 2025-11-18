#include "dialoglogclass.h"
#include "pascal_format.h"
#include "DWExtraItems/pascal_format_qt.h"

DialogLogClass::DialogLogClass() :
    DialogAbstractClass()
{
}

DialogLogClass::DialogLogClass(const DialogAbstractClass& Other) :
    DialogAbstractClass(Other)
{
}

/*Наименование параметра содержащего строку с заданным индексом*/
QString DialogLogClass::jsonParamName(int Index) const
{
    return QString::fromStdString(FormatStr("log.message.%d", FmtArgs<<Index));
}

/*Установка количества передаваемых строк лога*/
void DialogLogClass::setCount(int Count)
{
    setParameter("log.count", QVariant(Count));
}

/*Чтение количества передаваемых строк лога*/
int DialogLogClass::count() const
{
    return getParameter("log.count").toInt();
}

/*Установка размещаемого в логе текста*/
void DialogLogClass::setLogMessage(int Index, const QString& Msg)
{
    setParameter(jsonParamName(Index), QVariant(Msg));
}

/*Чтение размещаемого в логе текста*/
QString DialogLogClass::logMessage(int Index) const
{
    return getParameter(jsonParamName(Index)).toString();
}
