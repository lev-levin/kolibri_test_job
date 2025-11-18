#ifndef PASCAL_FORMAT_QT_H
#define PASCAL_FORMAT_QT_H

#include "../pascal_format.h"
#include <QString>
#include <QStringList>
#include <QDateTime>
#include <QVariant>
#include <QVariantMap>
#include <QVariantList>
#include <QtNetwork>
#include <QSsl>

/*Специализация FmtItem для отображения QString*/
template<> class FmtItem<QString>
{
private:
  QString m_String;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QString"; }
  /*Установка отображаемого значения*/
  void SetValue(const QString& Value) { m_String = Value; }
  /*Чтение отображаемого значения*/
  QString GetValue() const { return m_String; };
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    std::string fmt = FormatStr("%%%d.%d%s", FmtArgs<<Len<<Prec<<FmtSpec);
    return FormatStr(fmt, FmtArgs<<m_String.toStdString());
  }
};

/*Специализация FmtItem для отображения QStringList*/
template<> class FmtItem<QStringList>
{
private:
  QStringList m_List;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QStringList"; }
  /*Установка отображаемого значения*/
  void SetValue(const QStringList& Value) { m_List = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    std::string viewStr;
    for (const QString& str : m_List) {
      viewStr = FormatStr("%s; '%s'", FmtArgs<<viewStr<<str);
    }
    std::string fmt = FormatStr("%%%d.%d%s", FmtArgs<<Len<<Prec<<FmtSpec);
    return FormatStr(fmt, FmtArgs<<viewStr);
  }
};

/*Специализация FmtItem для отображения QDateTime*/
template<> class FmtItem<QDateTime>
{
private:
  QDateTime m_DateTime;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QDateTime"; }
  /*Установка отображаемого значения*/
  void SetValue(const QDateTime& Value) { m_DateTime = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    (void)Len;
    (void)Prec;
    if (FmtSpec == "s") return FormatStr("%s", FmtArgs<<m_DateTime.toString("dd.MM.yyyy hh:mm:ss.zzz"));
      else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

/*Специализация FmtItem для отображения QDate*/
template<> class FmtItem<QDate>
{
private:
  QDate m_Date;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QDate"; }
  /*Установка отображаемого значения*/
  void SetValue(const QDate& Value) { m_Date = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    (void)Len;
    (void)Prec;
    if (FmtSpec == "s") return FormatStr("%s", FmtArgs<<m_Date.toString("dd.MM.yyyy"));
      else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

/*Специализация FmtItem для отображения QTime*/
template<> class FmtItem<QTime>
{
private:
  QTime m_Time;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QTime"; }
  /*Установка отображаемого значения*/
  void SetValue(const QTime& Value) { m_Time = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    (void)Len;
    (void)Prec;
    if (FmtSpec == "s") return FormatStr("%s", FmtArgs<<m_Time.toString("hh.mm.ss.zzz"));
      else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

/*Специализация FmtItem для отображения QVariant*/
template<> class FmtItem<QVariant>
{
private:
  QVariant m_Variant;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QVariant"; }
  /*Установка отображаемого значения*/
  void SetValue(const QVariant& Value) { m_Variant = Value; }
  /*Чтение отображаемого значения*/
  QVariant GetValue() const { return m_Variant; };
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    (void)Len;
    (void)Prec;
    if (FmtSpec == "s") {
      return (m_Variant.isNull()) ? "<NULL>" : FormatStr("%s", FmtArgs<<m_Variant.toString());
    }
    else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

/*Специализация FmtItem для отображения QVariantMap*/
template<> class FmtItem<QVariantMap>
{
private:
  QVariantMap m_Map;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QVariantMap"; }
  /*Установка отображаемого значения*/
  void SetValue(const QVariantMap& Value) { m_Map = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    (void)Len;
    (void)Prec;
    if (FmtSpec == "s") {
      std::string result;
      for (auto mapItem = m_Map.begin(); mapItem != m_Map.end(); mapItem++) {
        std::string delm = (result.empty()) ? "" : "#";
        result += FormatStr("%s%s = %s", FmtArgs<<delm<<mapItem.key()<<mapItem.value());
      }
      return result;
    }
    else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

/*Специализация FmtItem для отображения QVariantList*/
template<> class FmtItem<QVariantList>
{
private:
  QVariantList m_List;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QVariantList"; }
  /*Установка отображаемого значения*/
  void SetValue(const QVariantList& Value) { m_List = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    (void)Len;
    (void)Prec;
    if (FmtSpec == "s") {
      std::string result;
      for (auto listItem = m_List.begin(); listItem != m_List.end(); listItem++) {
        std::string delm = (result.empty()) ? "" : "#";
        result += FormatStr("%s%s", FmtArgs<<delm<<*listItem);
      }
      return result;
    }
    else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

/*Специализация FmtItem для отображения QNetworkProxy::ProxyType*/
template<> class FmtItem<QNetworkProxy::ProxyType>
{
private:
  QNetworkProxy::ProxyType m_Type;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QNetworkProxy::ProxyType"; }
  /*Установка отображаемого значения*/
  void SetValue(const QNetworkProxy::ProxyType& Value) { m_Type = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    if (FmtSpec == "s") {
      switch (m_Type) {
        case QNetworkProxy::DefaultProxy: return "DefaultProxy";
        case QNetworkProxy::Socks5Proxy: return "Socks5Proxy";
        case QNetworkProxy::NoProxy: return "NoProxy";
        case QNetworkProxy::HttpProxy: return "HttpProxy";
        case QNetworkProxy::HttpCachingProxy: return "HttpCachingProxy";
        case QNetworkProxy::FtpCachingProxy: return "FtpCachingProxy";
        default: return "<<< UNDEFINED PROXY TYPE >>>";
      }
    }
    else if (FmtSpec == "d") {
      std::string fmt = FormatStr("%%%d.%dd", FmtArgs<<Len<<Prec<<FmtSpec);
      return FormatStr(fmt, FmtArgs<<(int)m_Type);
    }
    else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

/*Специализация FmtItem для отображения QAbstractSocket::SocketError*/
template<> class FmtItem<QAbstractSocket::SocketError>
{
private:
  QAbstractSocket::SocketError m_SocketError;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QAbstractSocket::SocketError"; }
  /*Установка отображаемого значения*/
  void SetValue(const QAbstractSocket::SocketError& Value) { m_SocketError = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    if (FmtSpec == "s") {
      switch (m_SocketError) {
        case QAbstractSocket::ConnectionRefusedError: return "QAbstractSocket::ConnectionRefusedError";
        case QAbstractSocket::RemoteHostClosedError: return "QAbstractSocket::RemoteHostClosedError";
        case QAbstractSocket::HostNotFoundError: return "QAbstractSocket::HostNotFoundError";
        case QAbstractSocket::SocketAccessError: return "QAbstractSocket::SocketAccessError";
        case QAbstractSocket::SocketResourceError: return "QAbstractSocket::SocketResourceError";
        case QAbstractSocket::SocketTimeoutError: return "QAbstractSocket::SocketTimeoutError";
        case QAbstractSocket::DatagramTooLargeError: return "QAbstractSocket::DatagramTooLargeError";
        case QAbstractSocket::NetworkError: return "QAbstractSocket::NetworkError";
        case QAbstractSocket::AddressInUseError: return "QAbstractSocket::AddressInUseError";
        case QAbstractSocket::SocketAddressNotAvailableError: return "QAbstractSocket::SocketAddressNotAvailableError";
        case QAbstractSocket::UnsupportedSocketOperationError: return "QAbstractSocket::UnsupportedSocketOperationError";
        case QAbstractSocket::UnfinishedSocketOperationError: return "QAbstractSocket::UnfinishedSocketOperationError";
        case QAbstractSocket::ProxyAuthenticationRequiredError: return "QAbstractSocket::ProxyAuthenticationRequiredError";
        case QAbstractSocket::SslHandshakeFailedError: return "QAbstractSocket::SslHandshakeFailedError";
        case QAbstractSocket::ProxyConnectionRefusedError: return "QAbstractSocket::ProxyConnectionRefusedError";
        case QAbstractSocket::ProxyConnectionClosedError: return "QAbstractSocket::ProxyConnectionClosedError";
        case QAbstractSocket::ProxyConnectionTimeoutError: return "QAbstractSocket::ProxyConnectionTimeoutError";
        case QAbstractSocket::ProxyNotFoundError: return "QAbstractSocket::ProxyNotFoundError";
        case QAbstractSocket::ProxyProtocolError: return "QAbstractSocket::ProxyProtocolError";
        case QAbstractSocket::OperationError: return "QAbstractSocket::OperationError";
        case QAbstractSocket::SslInternalError: return "QAbstractSocket::SslInternalError";
        case QAbstractSocket::SslInvalidUserDataError: return "QAbstractSocket::SslInvalidUserDataError";
        case QAbstractSocket::TemporaryError: return "QAbstractSocket::TemporaryError";
        case QAbstractSocket::UnknownSocketError: return "QAbstractSocket::UnknownSocketError";
        default: return "QAbstractSocket::<<< UNDEFINED SOCKET ERROR >>>";
      }
    }
    else if (FmtSpec == "d") {
      std::string fmt = FormatStr("%%%d.%dd", FmtArgs<<Len<<Prec<<FmtSpec);
      return FormatStr(fmt, FmtArgs<<(int)m_SocketError);
    }
    else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

/*Специализация FmtItem для отображения QAbstractSocket::SocketState*/
template<> class FmtItem<QAbstractSocket::SocketState>
{
private:
  QAbstractSocket::SocketState m_SocketState;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QAbstractSocket::SocketState"; }
  /*Установка отображаемого значения*/
  void SetValue(const QAbstractSocket::SocketState& Value) { m_SocketState = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    if (FmtSpec == "s") {
      switch (m_SocketState) {
        case QAbstractSocket::UnconnectedState: return "QAbstractSocket::UnconnectedState";
        case QAbstractSocket::HostLookupState: return "QAbstractSocket::HostLookupState";
        case QAbstractSocket::ConnectingState: return "QAbstractSocket::ConnectingState";
        case QAbstractSocket::ConnectedState: return "QAbstractSocket::ConnectedState";
        case QAbstractSocket::BoundState: return "QAbstractSocket::BoundState";
        case QAbstractSocket::ListeningState: return "QAbstractSocket::ListeningState";
        case QAbstractSocket::ClosingState: return "QAbstractSocket::ClosingState";
        default: return "QAbstractSocket::<<< UNDEFINED SOCKET STATE >>>";
      }
    }
    else if (FmtSpec == "d") {
      std::string fmt = FormatStr("%%%d.%dd", FmtArgs<<Len<<Prec<<FmtSpec);
      return FormatStr(fmt, FmtArgs<<(int)m_SocketState);
    }
    else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

/*Специализация FmtItem для отображения QNetworkReply::NetworkError*/
template<> class FmtItem<QNetworkReply::NetworkError>
{
private:
  QNetworkReply::NetworkError m_NetworkError;
public:
  /*Тип отображаемого значения*/
  std::string Type() { return "QNetworkReply::NetworkError"; }
  /*Установка отображаемого значения*/
  void SetValue(const QNetworkReply::NetworkError& Value) { m_NetworkError = Value; }
  /*Преобразование отображаемого значения в строку*/
  std::string ShowValue(const std::string& FmtSpec, int Len, int Prec)
  {
    if (FmtSpec == "s") {
      switch (m_NetworkError) {
        case QNetworkReply::NoError: return "QNetworkReply::NoError";
        case QNetworkReply::ConnectionRefusedError: return "QNetworkReply::ConnectionRefusedError";
        case QNetworkReply::RemoteHostClosedError: return "QNetworkReply:RemoteHostClosedError:";
        case QNetworkReply::HostNotFoundError: return "QNetworkReply::HostNotFoundError";
        case QNetworkReply::TimeoutError: return "QNetworkReply::TimeoutError";
        case QNetworkReply::OperationCanceledError: return "QNetworkReply::OperationCanceledError";
        case QNetworkReply::SslHandshakeFailedError: return "QNetworkReply::SslHandshakeFailedError";
        case QNetworkReply::TemporaryNetworkFailureError: return "QNetworkReply::TemporaryNetworkFailureError";
        case QNetworkReply::NetworkSessionFailedError: return "QNetworkReply:NetworkSessionFailedError:";
        case QNetworkReply::BackgroundRequestNotAllowedError: return "QNetworkReply::BackgroundRequestNotAllowedError";
        case QNetworkReply::TooManyRedirectsError: return "QNetworkReply::TooManyRedirectsError";
        case QNetworkReply::InsecureRedirectError: return "QNetworkReply::InsecureRedirectError";
        case QNetworkReply::UnknownNetworkError: return "QNetworkReply::UnknownNetworkError";
        case QNetworkReply::ProxyConnectionRefusedError: return "QNetworkReply::ProxyConnectionRefusedError";
        case QNetworkReply::ProxyConnectionClosedError: return "QNetworkReply::ProxyConnectionClosedError";
        case QNetworkReply::ProxyNotFoundError: return "QNetworkReply::ProxyNotFoundError";
        case QNetworkReply::ProxyTimeoutError: return "QNetworkReply::ProxyTimeoutError";
        case QNetworkReply::ProxyAuthenticationRequiredError: return "QNetworkReply::ProxyAuthenticationRequiredError";
        case QNetworkReply::UnknownProxyError: return "QNetworkReply::UnknownProxyError";
        case QNetworkReply::ContentAccessDenied: return "QNetworkReply::ContentAccessDenied";
        case QNetworkReply::ContentOperationNotPermittedError: return "QNetworkReply::ContentOperationNotPermittedError";
        case QNetworkReply::ContentNotFoundError: return "QNetworkReply::ContentNotFoundError";
        case QNetworkReply::AuthenticationRequiredError: return "QNetworkReply::AuthenticationRequiredError";
        case QNetworkReply::ContentReSendError: return "QNetworkReply::ContentReSendError";
        case QNetworkReply::ContentConflictError: return "QNetworkReply::ContentConflictError";
        case QNetworkReply::ContentGoneError: return "QNetworkReply::ContentGoneError";
        case QNetworkReply::UnknownContentError: return "QNetworkReply::UnknownContentError";
        case QNetworkReply::ProtocolUnknownError: return "QNetworkReply::ProtocolUnknownError";
        case QNetworkReply::ProtocolInvalidOperationError: return "QNetworkReply::ProtocolInvalidOperationError";
        case QNetworkReply::ProtocolFailure: return "QNetworkReply::ProtocolFailure";
        case QNetworkReply::InternalServerError: return "QNetworkReply::InternalServerError";
        case QNetworkReply::OperationNotImplementedError: return "QNetworkReply::OperationNotImplementedError";
        case QNetworkReply::ServiceUnavailableError: return "QNetworkReply::ServiceUnavailableError";
        case QNetworkReply::UnknownServerError: return "QNetworkReply::UnknownServerError";
        default: return "QNetworkReply::<<< UNDEFINED SOCKET STATE >>>";
      }
    }
    else if (FmtSpec == "d") {
      std::string fmt = FormatStr("%%%d.%dd", FmtArgs<<Len<<Prec<<FmtSpec);
      return FormatStr(fmt, FmtArgs<<(int)m_NetworkError);
    }
    else return FormatStr("Bad format spec for %s '%s'", FmtArgs<<Type()<<FmtSpec);
  }
};

#endif // PASCAL_FORMAT_QT_H
