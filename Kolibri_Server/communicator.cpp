#include "communicator.h"
#include "QApplication"
#include <QScreen>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800

Communicator::Communicator(QObject *parent) :
    QObject{parent},
    serverInfo{nullptr},
    serverListener{nullptr}
{
}

Communicator::~Communicator()
{
    serverThread.quit();
    serverThread.wait();
    delete serverInfo;
}

/*Обработчик подключения нового клиента к серверу*/
void Communicator::onConnectionAdded(TcpClient* NewClient)
{
    connect(NewClient, SIGNAL(connectionAttached(int,QString,bool)), serverInfo, SLOT(onConnectionAttached(int,QString,bool)), Qt::QueuedConnection);
    connect(NewClient, SIGNAL(connectionDropped(int)), serverInfo, SLOT(onConnectionDropped(int)), Qt::QueuedConnection);
    connect(
        NewClient, SIGNAL(netMetricsReceived(int,QDateTime,int,bool,double,bool)),
        serverInfo, SLOT(onNetMetricsReceived(int,QDateTime,int,bool,double,bool)),
        Qt::QueuedConnection
    );
    connect(
        NewClient, SIGNAL(devStatusReceived(int,QDateTime,int,bool,int,bool)),
        serverInfo, SLOT(onDevStatusReceived(int,QDateTime,int,bool,int,bool)),
        Qt::QueuedConnection
    );
    connect(
        NewClient, SIGNAL(logMessageReceived(int,QString)),
        serverInfo, SLOT(onLogMessageReceived(int,QString)),
        Qt::QueuedConnection
    );
}

/*Запуск работы сервера*/
void Communicator::start()
{
    /*Создаем, размещаем на экране и показывает окно мониторинга*/
    QSize scrSize = qApp->primaryScreen()->size();
    int winTitleHeight = QApplication::style()->pixelMetric(QStyle::PM_TitleBarHeight);
    QRect wPos((scrSize.width() - WINDOW_WIDTH) / 2, winTitleHeight, WINDOW_WIDTH, WINDOW_HEIGHT);
    serverInfo = new MainWindow(wPos);
    serverInfo->show();
    /*Создаем и запускаем поток управления*/
    serverListener = new TcpListener;
    serverListener->moveToThread(&serverThread);
    connect(&serverThread, SIGNAL(finished()), serverListener, SLOT(deleteLater()));
    connect(serverListener, SIGNAL(connectionAdded(TcpClient*)), this, SLOT(onConnectionAdded(TcpClient*)), Qt::QueuedConnection);
    connect(serverInfo, SIGNAL(activityChanged(int,bool)), serverListener, SLOT(onConnectionActivityChanged(int,bool)), Qt::QueuedConnection);
    connect(serverInfo, SIGNAL(settingsChanged(QVariantMap)), serverListener, SLOT(onSettingsChanged(QVariantMap)), Qt::QueuedConnection);
    serverThread.start();
}
