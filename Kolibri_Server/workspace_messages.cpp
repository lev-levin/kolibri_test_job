#include "workspace_messages.h"
#include <QDateTime>
#include "pascal_format.h"
#include "DWExtraItems/pascal_format_qt.h"

WorkSpace_Messages::WorkSpace_Messages(QWidget* parent) :
    QTableView{parent},
    messages{new QStandardItemModel(this)},
    tableCell{new Delegate_Messages(parent)}
{
    fillModelString({
        {"client", ""},
        {"type", ""},
        {"value", ""},
        {"time", ""},
        {"signal", ""}
    });

    messages->setHeaderData(0, Qt::Horizontal, tr("Client ID"));
    messages->setHeaderData(1, Qt::Horizontal, tr("Data type"));
    messages->setHeaderData(2, Qt::Horizontal, tr("Value"));
    messages->setHeaderData(3, Qt::Horizontal, tr("Time"));

    setModel(messages);
    setItemDelegateForColumn(0, tableCell);
    setItemDelegateForColumn(1, tableCell);
    setItemDelegateForColumn(2, tableCell);
    setItemDelegateForColumn(3, tableCell);
    setColumnHidden(4, true);
    messages->removeRow(0);
}

/*Заполнение строки модели*/
void WorkSpace_Messages::fillModelString(const QMap<QString, QString>& FillData)
{
    QString client = FillData.value("client");
    QString type = FillData.value("type");
    QString value = FillData.value("value");
    QString time = FillData.value("time");
    QString signal = FillData.value("signal");

    int rowIdx = -1;
    for (int i = 0; (i < messages->rowCount()) && (rowIdx == -1); i++) {
        QString c = messages->index(i, 0).data().toString();
        QString t = messages->index(i, 1).data().toString();
        if ((client == c) && (type == t)) rowIdx = i;
    }
    if (rowIdx == -1) {
        rowIdx = messages->rowCount();
        messages->setRowCount(rowIdx + 1);
    }
    messages->setItem(rowIdx, 0, new QStandardItem(client));
    messages->setItem(rowIdx, 1, new QStandardItem(type));
    messages->setItem(rowIdx, 2, new QStandardItem(value));
    messages->setItem(rowIdx, 3, new QStandardItem(time));
    messages->setItem(rowIdx, 4, new QStandardItem(signal));

    QStandardItem* item0 = messages->item(rowIdx, 0);
    Qt::ItemFlags flags0 = item0->flags();
    item0->setFlags(flags0 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));
    QStandardItem* item1 = messages->item(rowIdx, 1);
    Qt::ItemFlags flags1 = item1->flags();
    item1->setFlags(flags1 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));
    QStandardItem* item2 = messages->item(rowIdx, 2);
    Qt::ItemFlags flags2 = item2->flags();
    item2->setFlags(flags2 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));
    QStandardItem* item3 = messages->item(rowIdx, 3);
    Qt::ItemFlags flags3 = item3->flags();
    item3->setFlags(flags3 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));

}

/*Отображение сетевых метрик, полученных от клиента*/
void WorkSpace_Messages::showClientNetMetricsData(
    int ClientId, QDateTime RecvTime, int BandWidth, bool BWSignal, double LostPackets, bool LPSignal
)
{
    QDate d = RecvTime.date();
    QTime t = RecvTime.time();
    QString timeStr = QString::fromStdString(
        FormatStr("%2d.%2d.%4d %2d:%2d:%2d.%3d", FmtArgs<<d.day()<<d.month()<<d.year()<<t.hour()<<t.minute()<<t.second()<<t.msec())
    );
    QString lpStr = QString::fromStdString(FormatStr("%6.3f", FmtArgs<<LostPackets));
    fillModelString({
        {"client", QString::number(ClientId)},
        {"type", "netmetrics.bandwidth"},
        {"value", QString::number(BandWidth)},
        {"time", timeStr},
        {"signal", (BWSignal) ? "true" : "false"}
    });
    fillModelString({
        {"client", QString::number(ClientId)},
        {"type", "netmetrics.lostpackets"},
        {"value", lpStr},
        {"time", timeStr},
        {"signal", (LPSignal) ? "true" : "false"}
    });
}

/*Отображение параметров работы устройства, полученных от клиента*/
void WorkSpace_Messages::showClientDevStatusData(int ClientId, QDateTime RecvTime, int CpuUsage, bool CUSignal, int MemoryUsage, bool MUSignal)
{
    QDate d = RecvTime.date();
    QTime t = RecvTime.time();
    QString timeStr = QString::fromStdString(
        FormatStr("%2d.%2d.%4d %2d:%2d:%2d.%3d", FmtArgs<<d.day()<<d.month()<<d.year()<<t.hour()<<t.minute()<<t.second()<<t.msec())
    );
    fillModelString({
        {"client", QString::number(ClientId)},
        {"type", "devstatus.cpuusage"},
        {"value", QString::number(CpuUsage)},
        {"time", timeStr},
        {"signal", (CUSignal) ? "true" : "false"}
    });
    fillModelString({
        {"client", QString::number(ClientId)},
        {"type", "devstatus.memoryusage"},
        {"value", QString::number(MemoryUsage)},
        {"time", timeStr},
        {"signal", (MUSignal) ? "true" : "false"}
    });
}

/*Удаление сведений о клиенте*/
void WorkSpace_Messages::removeClient(int ClientId)
{
    for (int i = messages->rowCount() - 1; i >= 0; i--) {
        bool success = true;
        int id = messages->index(i, 0).data().toString().toInt(&success);
        if (success && (id == ClientId)) {
            messages->removeRow(i);
        }
    }
}
