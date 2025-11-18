#include "tcplistener.h"
#include "supportedsettings.h"
#include "DWExtraItems/pascal_format_qt.h"

TcpListener::TcpListener(QObject *parent) :
    QTcpServer{parent},
    m_Settings{settings::emptySettings()}
{
    connect(this, SIGNAL(newConnection()), this, SLOT(onNewConnection()));

    listen(QHostAddress::Any, 12345);
}

TcpListener::~TcpListener()
{
    close();
    std::for_each(m_Connections.begin(), m_Connections.end(), [](TcpClient* Client){ delete Client; });
}

/*Обработчик новых подключений*/
void TcpListener::onNewConnection()
{
    QTcpSocket* conn = nextPendingConnection();
    TcpClient* newClient = new TcpClient(m_ConnectionId++, conn);
    connect(newClient, SIGNAL(connectionDropped(int)), this, SLOT(onConnectionDropped(int)), Qt::QueuedConnection);
    m_Connections.push_back(newClient);
    emit connectionAdded(newClient);
}

/*Обработчик обрыва соединения с клиентом*/
void TcpListener::onConnectionDropped(int ClientId)
{
    std::vector<TcpClient*>::iterator it = std::find_if(m_Connections.begin(), m_Connections.end(),
        [ClientId](TcpClient* Client)->bool { return *Client == ClientId; }
    );
    if (it != m_Connections.end()) {
        delete *it;
        m_Connections.erase(it);
    }
}

/*Обработчик извещения об изменении признака запуска/останова клиента*/
void TcpListener::onConnectionActivityChanged(int ClientId, bool IsActive)
{
    std::vector<TcpClient*>::iterator it = std::find_if(m_Connections.begin(), m_Connections.end(),
        [ClientId](TcpClient* Client)->bool { return *Client == ClientId; }
    );
    if (it != m_Connections.end()) {
        if (IsActive) (*it)->changeSettings(m_Settings);   //если клиент будет активирован, передаем ему текущие настройки работы
        (*it)->changeActivity(IsActive);                   //отправляем клиенту команду активации/деактивации
    }
}

/*Обработчик извещения об изменении настроек*/
void TcpListener::onSettingsChanged(const QVariantMap& Settings)
{
    m_Settings = Settings;
    std::for_each(m_Connections.begin(), m_Connections.end(),             //передаем изменения в настройках всем подключенным клиентам
        [this](TcpClient* Client) { Client->changeSettings(m_Settings); }
    );
}
