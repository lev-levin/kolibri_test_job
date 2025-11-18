//************************************************************
// Подключение к KOLIBRI-SERVER
//************************************************************

#ifndef SERVERCONNECTOR_H_
#define SERVERCONNECTOR_H_

#include <QObject>
#include <QAbstractSocket>
#include <QTcpSocket>
#include <QTimer>
#include <QDateTime>
#include "netmetricscalculator.h"
#include "devstatuscalculator.h"
#include "logmessagescalculator.h"
#include "jsonparser.h"
#include "dialogauthclass.h"
#include "dialogactivityclass.h"
#include "dialognetmetricsclass.h"
#include "dialogdevstatusclass.h"
#include "dialoglogclass.h"
#include "dialogsettingsclass.h"

class ServerConnector : public QObject
{
    Q_OBJECT
public:
    explicit ServerConnector(QObject *parent = nullptr);
    ~ServerConnector();
private:
    /*Перечень допустимых состояний объекта*/
    enum Enum_ConnectorState {
        csWaitForConnect,                        //ожидание наступления времени переподключения
        csNotConnected,                          //не подключен к серверу
        csConnecting,                            //идет процесс подключения к серверу
        csConnected,                             //подключен к серверу
        csAccessGranted,                         //сервер разрешил подключение
        csAccessDenied,                          //сервер запретил подключение
        csNotWork                                //прекращение работы с сервером после запрета подключения
    };
private:
    Enum_ConnectorState m_PreviousState;         //предыдущее состояние объекта
    Enum_ConnectorState m_CurrentState;          //текущее состояние объекта
    QTimer m_StateTimer;                         //таймер, управляющий состояниями объекта
    QDateTime m_DisconnectTime;                  //время потери соединения с сервером (используется для состояния csWaitForConnect)
    QTcpSocket m_Socket;                         //сокет для связи с KOLIBRI-SERVER
    JsonParser m_Parser;                         //объект, извлекающий json-документы из входящих данных
    NetMetricsCalculator m_NetCalculator;        //вычислитель сетевых метрик
    DevStatusCalculator m_DevCalculator;         //вычислитель параметров работы устройства
    LogMessagesCalculator m_LogCalculator;       //вычислитель строк лога
    /*Отображение изменения состояния объекта*/
    void showCurrentState();
    /*Проверка наступления времени переподключения к серверу*/
    void checkReconnectTime();
    /*Попытка подключения к серверу*/
    void attemptToConnect();
    /*Отправка запроса авторизации на сервер*/
    void sendAuthRequest();
    /*Обработка ответа на запрос авторизации от сервера*/
    void processAuthReply(DialogAuthClass* Reply);
    /*Обработка команды сервера пуска/останова работы*/
    void processActivityRequest(DialogActivityClass* Request);
    /*Обработка команды сервера на изменение значений параметров*/
    void processSettingsRequest(DialogSettingsClass* Request);
    /*Запрет передачи сигналов о произведенных измерениях*/
    void disableData();
    /*Разрешение передачи сигналов о произведенных измерениях*/
    void enableData();
private slots:
    /*Обработчик изменения состояния подключения к серверу*/
    void onConnectionStateChanged(QAbstractSocket::SocketState AState);
    /*Обработчик принимаемых от сервера данных*/
    void onServerDataReceived();
    /*Обработчик входящих json-документов*/
    void onInputJsonReady(const QByteArray& InputJsonData);
    /*Цикл работы таймера, управляющего состояниями объекта*/
    void onStateTimer();
    /*Обработчик данных сетевых метрик*/
    void onNetDataReady();
    /*Обработчик данных параметров работы устройства*/
    void onDevDataReady();
    /*Обработчик данных лога*/
    void onLogDataReady();
signals:
    void logState(const QString& StateMessage);
};

#endif // SERVERCONNECTOR_H_
