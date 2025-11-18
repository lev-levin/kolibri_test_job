#include "workspace_log.h"

WorkSpace_Log::WorkSpace_Log(QWidget* parent) :
    QTableView{parent},
    messages{new QStandardItemModel(this)}
{
    fillModelString({
        {"client", ""},
        {"message", ""}
    });

    messages->setHeaderData(0, Qt::Horizontal, tr("Client ID"));
    messages->setHeaderData(1, Qt::Horizontal, tr("Message"));

    setModel(messages);
}

/*Заполнение строки модели*/
void WorkSpace_Log::fillModelString(const QMap<QString, QString>& FillData)
{
    QString client = FillData.value("client");
    QString message = FillData.value("message");

    int newRowIdx = messages->rowCount();
    messages->setRowCount(newRowIdx + 1);
    messages->setItem(newRowIdx, 0, new QStandardItem(client));
    messages->setItem(newRowIdx, 1, new QStandardItem(message));

    QStandardItem* item0 = messages->item(newRowIdx, 0);
    Qt::ItemFlags flags0 = item0->flags();
    item0->setFlags(flags0 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));
    QStandardItem* item1 = messages->item(newRowIdx, 1);
    Qt::ItemFlags flags1 = item1->flags();
    item1->setFlags(flags1 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));

}

/*Отображение записи лога, полученной от клиента*/
void WorkSpace_Log::showLogData(int ClientId, const QString& LogMessage)
{
    fillModelString({
        {"client", QString::number(ClientId)},
        {"message", LogMessage},
    });
}
