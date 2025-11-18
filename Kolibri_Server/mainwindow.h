#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "workspace.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(const QRect& WindowPos, QWidget* parent = nullptr);
    ~MainWindow();
private:
    WorkSpace* m_workSpace;
private slots:
    /*Обработчик извещения от редактора настроек о применении новых настроек*/
    void onSettingsApplied();
public slots:
    /*Обработчик появления нового подключения*/
    void onConnectionAttached(int ClientId, const QString& ClientAddress, bool ClientOn);
    /*Обработчик исчезновения подключения*/
    void onConnectionDropped(int ClientId);
    /*Обработчик получения сетевых метрик*/
    void onNetMetricsReceived(int ClientId, QDateTime RecvTime, int BandWidth, bool BWSignal, double LostPackets, bool LPSignal);
    /*Обработчик получения параметров работы устройства*/
    void onDevStatusReceived(int ClientId, QDateTime RecvTime, int CpuUsage, bool CUSignal, int MemoryUsage, bool MUSignal);
    /*Обработчик получения строки лога*/
    void onLogMessageReceived(int ClientId, const QString& LogMessage);
signals:
    /*Извещение об изменении признака запуска/останова клиента*/
    void activityChanged(int ConnectionId, bool IsActive);
    /*Извещение об изменении настроек*/
    void settingsChanged(const QVariantMap& Settings);
};
#endif // MAINWINDOW_H
