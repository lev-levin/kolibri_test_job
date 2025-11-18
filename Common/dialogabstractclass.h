#ifndef DIALOGABSTRACTCLASS_H
#define DIALOGABSTRACTCLASS_H

#include <QVariantMap>
#include <QJsonDocument>
#include <QByteArray>
#include <memory>
#include "supportedrequests.h"

class DialogAbstractClass
{
public:
    DialogAbstractClass();
    DialogAbstractClass(const DialogAbstractClass& Other);
    virtual ~DialogAbstractClass() {}
private:
    std::shared_ptr<QVariantMap> m_DialogData;   //передаваемые данные
protected:
    /*Тип обслуживаемого запроса*/
    virtual Enum_RequestType abstRequestType() const = 0;
    /*Добавление/установка значения передаваемого параметра*/
    void setParameter(const QString& ParameterName, const QVariant& ParameterValue);
    /*Чтение полученного параметра*/
    QVariant getParameter(const QString& ParameterName) const;
    /*Проверка наличия параметра*/
    bool parameterExists(const QString& ParameterName) const;
public:
    /*Тип обслуживаемого запроса*/
    Enum_RequestType type() const { return abstRequestType(); }
    /*Формирование бинарных данных для передачи*/
    QByteArray buildData();
    /*Обработка полученных бинарных данных*/
    void setData(const QByteArray& RecvData);
};

#endif // DIALOGABSTRACTCLASS_H
