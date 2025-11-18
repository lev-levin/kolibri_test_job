#ifndef COMMUNICATOR_H
#define COMMUNICATOR_H

#include <QObject>
#include <QThread>

#include "mainwindow.h"
#include "tcplistener.h"
#include "tcpclient.h"

class Communicator : public QObject
{
    Q_OBJECT
public:
    explicit Communicator(QObject *parent = nullptr);
    ~Communicator();
private:
    MainWindow *serverInfo;                      //окно мониторинга
    QThread serverThread;                        //поток управления
    TcpListener* serverListener;                 //обработчик входящих подключений
private slots:
    /*Обработчик подключения нового клиента к серверу*/
    void onConnectionAdded(TcpClient* NewClient);
public:
    /*Запуск работы сервера*/
    void start();
signals:
};

#endif // COMMUNICATOR_H
