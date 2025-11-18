#include "supportedrequests.h"
#include <vector>
#include <algorithm>

class RequestDef
{
private:
    Enum_RequestType m_ReqType;
    QString m_ReqHeader;
public:
    RequestDef(Enum_RequestType ReqType, const QString& ReqHeader) :
        m_ReqType{ReqType}, m_ReqHeader{ReqHeader}
    {
    }
    Enum_RequestType reqType() const { return m_ReqType; }
    QString reqHeader() const { return m_ReqHeader; }
    bool operator==(Enum_RequestType ReqType) const { return m_ReqType == ReqType; }
    bool operator==(const QString& ReqHeader) const { return m_ReqHeader == ReqHeader; }
};

std::vector<RequestDef> ReqDefs{
    {reqAuth, "Auth"},
    {reqActivity, "Activity"},
    {reqNetMetrics, "NetMetrics"},
    {reqDevStatus, "DevStatus"},
    {reqLog, "Log"},
    {reqSettings, "Settings"},
    {reqOK, "OK"}
};

/*Заголовок запроса в зависимости от его типа*/
QString getRequestHeader(Enum_RequestType RequestType)
{
    std::vector<RequestDef>::iterator it = std::find(ReqDefs.begin(), ReqDefs.end(), RequestType);
    return (it == ReqDefs.end()) ? "" : it->reqHeader();
}

/*Тип запроса в зависимости от его заголовка*/
Enum_RequestType getRequestType(const QString& RequestHeader)
{
    std::vector<RequestDef>::iterator it = std::find(ReqDefs.begin(), ReqDefs.end(), RequestHeader);
    return (it == ReqDefs.end()) ? reqEmpty : it->reqType();
}
