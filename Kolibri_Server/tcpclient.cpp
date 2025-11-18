#include "tcpclient.h"
#include <memory>
#include "dialogemptyclass.h"
#include "DWExtraItems/pascal_format_qt.h"

TcpClient::TcpClient(uint Id, QTcpSocket* Socket, QObject* parent) :
    QObject{parent},
    m_ClientId{Id},
    m_ClientSocket{Socket}
{
    connect(m_ClientSocket, SIGNAL(stateChanged(QAbstractSocket::SocketState)), this, SLOT(onStateChanged(QAbstractSocket::SocketState)));
    connect(m_ClientSocket, SIGNAL(readyRead()), this, SLOT(onClientDataReceived()));
}

/*Проверка возможности авторизации клиента*/
bool TcpClient::accessGranted()
{
    return true;
}

/*Обработчик запроса авторизации от клиента*/
void TcpClient::processAuthRequest(DialogAuthClass* AuthRequest)
{
    bool isGranted = accessGranted();
    AuthRequest->setAccess(isGranted);
    m_ClientSocket->write(AuthRequest->buildData());
    if (isGranted) {
        emit connectionAttached(m_ClientId, m_ClientSocket->peerAddress().toString(), false);
    }
}

/*Ответ на полученные от клиента данные*/
void TcpClient::sendDataOk()
{
    DialogOkClass okReply;
    m_ClientSocket->write(okReply.buildData());
}

/*Обработчик полученных от клиента данных сетевых метрик*/
void TcpClient::processNetMetricsRequest(DialogNetMetricsClass* NetMetrics)
{
    QDateTime recvTime = QDateTime::currentDateTime();
    int bandWidth = NetMetrics->bandWidth();
    bool bwSignal = NetMetrics->bandWidthSignal();
    double lostPackets = NetMetrics->lostPackets();
    bool lpSignal = NetMetrics->lostPacketsSignal();
    emit netMetricsReceived(m_ClientId, recvTime, bandWidth, bwSignal, lostPackets, lpSignal);
    sendDataOk();
}

/*Обработчик полученных от клиента данных параметров работы устройства*/
void TcpClient::processDevStatusRequest(DialogDevStatusClass* DevStatus)
{
    QDateTime recvTime = QDateTime::currentDateTime();
    int cpuUsage = DevStatus->cpuUsage();
    bool cuSignal = DevStatus->cpuUsageSignal();
    int memoryUsage = DevStatus->memoryUsage();
    bool muSignal = DevStatus->memoryUsageSignal();
    emit devStatusReceived(m_ClientId, recvTime, cpuUsage, cuSignal, memoryUsage, muSignal);
    sendDataOk();
}

/*Обработчик полученных от клиента данных лога*/
void TcpClient::processLogRequest(DialogLogClass* LogData)
{
    int count = LogData->count();
    for (int i = 0; i < count; i++) {
        QString logMessage = LogData->logMessage(i);
        emit logMessageReceived(m_ClientId, logMessage);
    }
    sendDataOk();
}

/*Обработка изменения состояния подключения*/
void TcpClient::onStateChanged(QAbstractSocket::SocketState State)
{
    switch (State) {
        case QAbstractSocket::UnconnectedState: {
            emit connectionDropped(m_ClientId);
            break;
        }
    }
}

/*Обработка запросов, поступающих от клиента*/
void TcpClient::onClientDataReceived()
{
    QByteArray recvData = m_ClientSocket->readAll();
    DialogEmptyClass analizer;
    analizer.setData(recvData);
    std::unique_ptr<DialogAbstractClass> receiver(analizer.createDialog());
    if (receiver) {
        switch (receiver->type()) {
            case reqAuth: {
                processAuthRequest(dynamic_cast<DialogAuthClass*>(receiver.get()));
                break;
            }
            case reqNetMetrics: {
                processNetMetricsRequest(dynamic_cast<DialogNetMetricsClass*>(receiver.get()));
                break;
            }
            case reqDevStatus: {
                processDevStatusRequest(dynamic_cast<DialogDevStatusClass*>(receiver.get()));
                break;
            }
            case reqLog: {
                processLogRequest(dynamic_cast<DialogLogClass*>(receiver.get()));
                break;
            }
        }
    }
    else {
        sendDataOk();
    }
}

/*Передача команды на изменение текущей активности клиента*/
void TcpClient::changeActivity(bool IsActive)
{
    DialogActivityClass sender;
    sender.setActivity(IsActive);
    m_ClientSocket->write(sender.buildData());
}

/*Передача команды на изменение текущих настроек клиента*/
void TcpClient::changeSettings(const QVariantMap& Settings)
{
    DialogSettingsClass sender;
    sender.setSettings(Settings);
    m_ClientSocket->write(sender.buildData());
}
