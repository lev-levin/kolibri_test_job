#include "mainwindow.h"
#include <QDateTime>

MainWindow::MainWindow(const QRect& WindowPos, QWidget* parent) :
    QMainWindow{parent},
    m_workSpace{new WorkSpace(this)}
{
    setGeometry(WindowPos);
    setCentralWidget(m_workSpace);
    connect(m_workSpace->events(), SIGNAL(activityChanged(int,bool)), this, SIGNAL(activityChanged(int,bool)));
    connect(m_workSpace->settings(), SIGNAL(settingsApplied()), this, SLOT(onSettingsApplied()));
}

MainWindow::~MainWindow()
{
}

/*Обработчик извещения от редактора настроек о применении новых настроек*/
void MainWindow::onSettingsApplied()
{
    emit settingsChanged(m_workSpace->settings()->storedSettings());
}

/*Обработчик появления нового подключения*/
void MainWindow::onConnectionAttached(int ClientId, const QString& ClientAddress, bool ClientOn)
{
    m_workSpace->events()->showNewClient(ClientId, ClientAddress, ClientOn);
}

/*Обработчик исчезновения подключения*/
void MainWindow::onConnectionDropped(int ClientId)
{
    m_workSpace->events()->removeClient(ClientId);
    m_workSpace->messages()->removeClient(ClientId);
}

/*Обработчик получения сетевых метрик*/
void MainWindow::onNetMetricsReceived(int ClientId, QDateTime RecvTime, int BandWidth, bool BWSignal, double LostPackets, bool LPSignal)
{
    m_workSpace->messages()->showClientNetMetricsData(ClientId, RecvTime, BandWidth, BWSignal, LostPackets, LPSignal);
}

/*Обработчик получения параметров работы устройства*/
void MainWindow::onDevStatusReceived(int ClientId, QDateTime RecvTime, int CpuUsage, bool CUSignal, int MemoryUsage, bool MUSignal)
{
    m_workSpace->messages()->showClientDevStatusData(ClientId, RecvTime, CpuUsage, CUSignal, MemoryUsage, MUSignal);
}

/*Обработчик получения строки лога*/
void MainWindow::onLogMessageReceived(int ClientId, const QString& LogMessage)
{
    m_workSpace->log()->showLogData(ClientId, LogMessage);
}

