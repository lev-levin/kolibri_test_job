#include "dialogabstractclass.h"
#include "DWExtraItems/pascal_format_qt.h"

DialogAbstractClass::DialogAbstractClass() :
    m_DialogData{new QVariantMap}
{
}

DialogAbstractClass::DialogAbstractClass(const DialogAbstractClass& Other) :
    m_DialogData{Other.m_DialogData}
{
}

/*Добавление/установка значения передаваемого параметра*/
void DialogAbstractClass::setParameter(const QString& ParameterName, const QVariant& ParameterValue)
{
    (*m_DialogData)[ParameterName] = ParameterValue;
}

/*Чтение полученного параметра*/
QVariant DialogAbstractClass::getParameter(const QString& ParameterName) const
{
    return (*m_DialogData)[ParameterName];
}

/*Проверка наличия параметра*/
bool DialogAbstractClass::parameterExists(const QString& ParameterName) const
{
    auto pos = (*m_DialogData).find(ParameterName);
    return pos != (*m_DialogData).end();
}

/*Формирование бинарных данных для передачи*/
QByteArray DialogAbstractClass::buildData()
{
    setParameter("type", QVariant(getRequestHeader(abstRequestType())));
    return QJsonDocument::fromVariant(*m_DialogData).toJson();
}

/*Обработка полученных бинарных данных*/
void DialogAbstractClass::setData(const QByteArray& RecvData)
{
    (*m_DialogData).clear();
    QJsonParseError parseError;
    QJsonDocument jdoc = QJsonDocument::fromJson(RecvData, &parseError);
    if (!jdoc.isNull()) {
        *m_DialogData = jdoc.toVariant().toMap();
    }
}
