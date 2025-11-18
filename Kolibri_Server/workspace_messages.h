#ifndef WORKSPACE_MESSAGES_H
#define WORKSPACE_MESSAGES_H

#include <QTableView>
#include <QStandardItemModel>
#include <delegate_messages.h>

class WorkSpace_Messages : public QTableView
{
    Q_OBJECT
public:
    explicit WorkSpace_Messages(QWidget* parent = nullptr);
private:
    QStandardItemModel* messages;                //отображаемая в таблице модель данных
    Delegate_Messages* tableCell;                //делегат, выполняющий отрисовку ячеек таблицы
    /*Заполнение строки модели*/
    void fillModelString(const QMap<QString, QString>& FillData);
public:
    /*Отображение сетевых метрик, полученных от клиента*/
    void showClientNetMetricsData(int ClientId, QDateTime RecvTime, int BandWidth, bool BWSignal, double LostPackets, bool LPSignal);
    /*Отображение параметров работы устройства, полученных от клиента*/
    void showClientDevStatusData(int ClientId, QDateTime RecvTime, int CpuUsage, bool CUSignal, int MemoryUsage, bool MUSignal);
    /*Удаление сведений о клиенте*/
    void removeClient(int ClientId);
};

#endif // WORKSPACE_MESSAGES_H
