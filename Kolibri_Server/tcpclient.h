#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QTcpSocket>
#include "dialogabstractclass.h"
#include "dialogokclass.h"
#include "dialogauthclass.h"
#include "dialogactivityclass.h"
#include "dialognetmetricsclass.h"
#include "dialogdevstatusclass.h"
#include "dialoglogclass.h"
#include "dialogsettingsclass.h"

class TcpClient : public QObject
{
    Q_OBJECT
public:
    TcpClient(uint Id, QTcpSocket* Socket, QObject *parent = nullptr);
private:
    uint m_ClientId;                             //идентификатор клиента
    QTcpSocket* m_ClientSocket;                  //сокет, обслуживающий клиента
    /*Проверка возможности авторизации клиента*/
    bool accessGranted();
    /*Обработчик запроса авторизации от клиента*/
    void processAuthRequest(DialogAuthClass* AuthRequest);
    /*Ответ на полученные от клиента данные*/
    void sendDataOk();
    /*Обработчик полученных от клиента данных сетевых метрик*/
    void processNetMetricsRequest(DialogNetMetricsClass* NetMetrics);
    /*Обработчик полученных от клиента данных параметров работы устройства*/
    void processDevStatusRequest(DialogDevStatusClass* DevStatus);
    /*Обработчик полученных от клиента данных лога*/
    void processLogRequest(DialogLogClass* LogData);
private slots:
    /*Обработка изменения состояния подключения*/
    void onStateChanged(QAbstractSocket::SocketState State);
    /*Обработка запросов, поступающих от клиента*/
    void onClientDataReceived();
public:
    /*Идентификатор клиента*/
    uint clientId() const { return m_ClientId; }
    /*Сравнение с заданным идентификатором (для std::find)*/
    bool operator==(uint Id) const { return m_ClientId == Id; }
    /*Передача команды на изменение текущей активности клиента*/
    void changeActivity(bool IsActive);
    /*Передача команды на изменение текущих настроек клиента*/
    void changeSettings(const QVariantMap& Settings);
signals:
    /*Извещение о появлении нового подключения*/
    void connectionAttached(int ClientId, const QString& ClientAddress, bool ClientOn);
    /*Извещение об исчезновении подключения*/
    void connectionDropped(int ClientId);
    /*Извещение о получении сетевых метрик*/
    void netMetricsReceived(int ClientId, QDateTime RecvTime, int BandWidth, bool BWSignal, double LostPackets, bool LPSignal);
    /*Извещение о получении параметров работы устройства*/
    void devStatusReceived(int ClientId, QDateTime RecvTime, int CpuUsage, bool CUSignal, int MemoryUsage, bool MUSignal);
    /*Извещение о получении строки лога*/
    void logMessageReceived(int m_ClientId, const QString& logMessage);
};

#endif // TCPCLIENT_H
