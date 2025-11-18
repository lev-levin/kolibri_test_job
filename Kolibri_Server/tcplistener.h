#ifndef TCPLISTENER_H
#define TCPLISTENER_H

#include <QTcpServer>
#include <vector>
#include "tcpclient.h"

class TcpListener : public QTcpServer
{
    Q_OBJECT
public:
    explicit TcpListener(QObject *parent = nullptr);
    ~TcpListener();
private:
private:
    uint m_ConnectionId;                         //идентификатор входящего подключения
    std::vector<TcpClient*> m_Connections;       //список подключенных клиентов
    QVariantMap m_Settings;                      //сохраненные настройки работы клиентов
private slots:
    /*Обработчик новых подключений*/
    void onNewConnection();
    /*Обработчик обрыва соединения с клиентом*/
    void onConnectionDropped(int ClientId);
public slots:
    /*Обработчик извещения об изменении признака запуска/останова клиента*/
    void onConnectionActivityChanged(int ClientId, bool IsActive);
    /*Обработчик извещения об изменении настроек*/
    void onSettingsChanged(const QVariantMap& Settings);
signals:
    /*Извещение о появлении нового соединения с клиентом*/
    void connectionAdded(TcpClient* NewClient);
};

#endif // TCPLISTENER_H
