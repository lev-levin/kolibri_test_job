#include "serverconnector.h"
#include <memory>
#include "dialogemptyclass.h"
#include "DWExtraItems/pascal_format_qt.h"

ServerConnector::ServerConnector(QObject *parent) :
    QObject{parent},
    m_PreviousState{csNotConnected},
    m_CurrentState{csNotConnected}
{
    connect(
        &m_Socket, SIGNAL(stateChanged(QAbstractSocket::SocketState)), this, SLOT(onConnectionStateChanged(QAbstractSocket::SocketState))
    );
    connect(&m_Socket, SIGNAL(readyRead()), this, SLOT(onServerDataReceived()));
    connect(&m_Parser, SIGNAL(jsonFound(QByteArray)), this, SLOT(onInputJsonReady(QByteArray)));
    connect(&m_StateTimer, SIGNAL(timeout()), this, SLOT(onStateTimer()));
    connect(&m_NetCalculator, SIGNAL(netDataReady()), this, SLOT(onNetDataReady()));
    connect(&m_DevCalculator, SIGNAL(devDataReady()), this, SLOT(onDevDataReady()));
    connect(&m_LogCalculator, SIGNAL(logDataReady()), this, SLOT(onLogDataReady()));
    m_StateTimer.setSingleShot(false);
    m_StateTimer.setInterval(20);
    m_StateTimer.start();
}

ServerConnector::~ServerConnector()
{
    m_Socket.close();
}

/*Отображение изменения состояния объекта*/
void ServerConnector::showCurrentState()
{
    QString stateText = "";
    switch (m_CurrentState) {
        case csWaitForConnect: {
            stateText = tr("No connection");
            break;
        }
        case csConnecting: {
            stateText = tr("Attempt to connecting");
            break;
        }
        case csConnected: {
            stateText = tr("Connection established");
            break;
        }
        case csAccessGranted: {
            stateText = tr("Access granted");
            break;
        }
        case csAccessDenied: {
            stateText = tr("Access denied");
            break;
        }
        case csNotWork: {
            stateText = tr("Work stopped");
            break;
        }
    }
    if (stateText != "") {
        emit logState(stateText);
    }
}

/*Проверка наступления времени переподключения к серверу*/
void ServerConnector::checkReconnectTime()
{
    if (m_DisconnectTime.msecsTo(QDateTime::currentDateTime()) >= 5000) m_CurrentState = csNotConnected;
}

/*Попытка подключения к серверу*/
void ServerConnector::attemptToConnect()
{
    m_Socket.close();
    m_Socket.connectToHost("localhost", 12345);
    m_CurrentState = csConnecting;
}

/*Отправка запроса авторизации на сервер*/
void ServerConnector::sendAuthRequest()
{
    DialogAuthClass req;
    req.setAccess(true);
    m_Socket.write(req.buildData());
}

/*Обработка ответа на запрос авторизации от сервера*/
void ServerConnector::processAuthReply(DialogAuthClass* Reply)
{
    if (m_CurrentState == csConnected) {
        m_CurrentState = (Reply->accessGranted()) ? csAccessGranted : csAccessDenied;
    }
    else {
        emit logState(tr("Unexpected server reply"));
    }
}

/*Обработка команды сервера пуска/останова работы*/
void ServerConnector::processActivityRequest(DialogActivityClass* Request)
{
    if (m_CurrentState == csAccessGranted) {
        bool isActive = Request->checkActivity();
        if (isActive) {
            m_NetCalculator.start();
            m_DevCalculator.start();
            m_LogCalculator.start();
        }
        else {
            m_NetCalculator.stop();
            m_DevCalculator.stop();
            m_LogCalculator.stop();
        }
    }
    else {
        emit logState(tr("Unexpected server reply"));
    }
}

/*Обработка команды сервера на изменение значений параметров*/
void ServerConnector::processSettingsRequest(DialogSettingsClass* Request)
{
    m_NetCalculator.setBandWidthSignalPoint(Request->minBandWidth());
    m_NetCalculator.setLostPacketsSignalPoint(Request->maxLostPackets());
    m_DevCalculator.setCpuUsageSignalPoint(Request->maxCpuUsage());
    m_DevCalculator.setMemoryUsageSignalPoint(Request->maxMemoryUsage());
}

/*Запрет передачи сигналов о произведенных измерениях*/
void ServerConnector::disableData()
{
    m_NetCalculator.setEnabled(false);
    m_DevCalculator.setEnabled(false);
    m_LogCalculator.setEnabled(false);
}

/*Разрешение передачи сигналов о произведенных измерениях*/
void ServerConnector::enableData()
{
    m_NetCalculator.setEnabled(true);
    m_DevCalculator.setEnabled(true);
    m_LogCalculator.setEnabled(true);
}

/*Обработчик изменения состояния подключения к серверу*/
void ServerConnector::onConnectionStateChanged(QAbstractSocket::SocketState AState)
{
    switch (AState) {
        case QAbstractSocket::ConnectedState: {
            m_CurrentState = csConnected;
            break;
        }
        case QAbstractSocket::UnconnectedState: {
            m_CurrentState = csWaitForConnect;
            m_DisconnectTime = QDateTime::currentDateTime();
            break;
        }
    }
}

/*Обработчик принимаемых от сервера данных*/
void ServerConnector::onServerDataReceived()
{
    QByteArray recvData = m_Socket.readAll();
    m_Parser.processInputData(recvData);
}

/*Обработчик входящих json-документов*/
void ServerConnector::onInputJsonReady(const QByteArray& InputJsonData)
{
    DialogEmptyClass analizer;
    analizer.setData(InputJsonData);
    std::unique_ptr<DialogAbstractClass> receiver(analizer.createDialog());
    if (receiver) {
        switch (receiver->type()) {
            case reqAuth: {
                processAuthReply(dynamic_cast<DialogAuthClass*>(receiver.get()));
                break;
            }
            case reqActivity: {
                processActivityRequest(dynamic_cast<DialogActivityClass*>(receiver.get()));
                break;
            }
            case reqSettings: {
                processSettingsRequest(dynamic_cast<DialogSettingsClass*>(receiver.get()));
                break;
            }
            case reqOK: {
                enableData();
                break;
            }
            default: {
                emit logState(tr("Unexpected server reply"));
            }
        }
    }
}

/*Цикл работы таймера, управляющего состояниями объекта*/
void ServerConnector::onStateTimer()
{
    if (m_CurrentState != m_PreviousState) {
        showCurrentState();
        m_PreviousState = m_CurrentState;
    }
    switch (m_CurrentState) {
        case csWaitForConnect: {
            checkReconnectTime();
            break;
        }
        case csNotConnected: {
            attemptToConnect();
            break;
        }
        case csConnecting: break;
        case csConnected: {
            sendAuthRequest();
            break;
        }
        case csAccessGranted: {
            break;
        }
        case csAccessDenied: {
            m_CurrentState = csNotWork;
            break;
        }
    }
}

/*Обработчик данных сетевых метрик*/
void ServerConnector::onNetDataReady()
{
    disableData();
    DialogNetMetricsClass req;
    req.setBandWidth(m_NetCalculator.bandWidth());
    req.setBandWidthSignal(m_NetCalculator.bandWidthSignal());
    req.setLostPackets(m_NetCalculator.lostPackets());
    req.setLostPacketsSignal(m_NetCalculator.lostPacketsSignal());
    m_Socket.write(req.buildData());
}

/*Обработчик данных параметров работы устройства*/
void ServerConnector::onDevDataReady()
{
    disableData();
    DialogDevStatusClass req;
    req.setCpuUsage(m_DevCalculator.cpuUsage());
    req.setCpuUsageSignal(m_DevCalculator.cpuUsageSignal());
    req.setMemoryUsage(m_DevCalculator.memoryUsage());
    req.setMemoryUsageSignal(m_DevCalculator.memoryUsageSignal());
    m_Socket.write(req.buildData());
}

/*Обработчик данных лога*/
void ServerConnector::onLogDataReady()
{
    disableData();
    DialogLogClass req;
    int count = m_LogCalculator.logCount();
    req.setCount(count);
    for (int i = 0; i < count; i++) {
        req.setLogMessage(i, m_LogCalculator.logString(i));
    }
    m_Socket.write(req.buildData());
}
