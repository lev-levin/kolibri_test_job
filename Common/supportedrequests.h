#ifndef SUPPORTEDREQUESTS_H
#define SUPPORTEDREQUESTS_H

#include <QString>

/*Поддерживаемые типы запросов*/
enum Enum_RequestType {
    reqEmpty,
    reqAuth,
    reqActivity,
    reqNetMetrics,
    reqDevStatus,
    reqLog,
    reqSettings,
    reqOK
};

/*Заголовок запроса в зависимости от его типа*/
QString getRequestHeader(Enum_RequestType RequestType);
/*Тип запроса в зависимости от его заголовка*/
Enum_RequestType getRequestType(const QString& RequestHeader);

#endif // SUPPORTEDREQUESTS_H
