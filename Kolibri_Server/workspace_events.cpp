#include "workspace_events.h"
#include <QHeaderView>
#include "DWExtraItems/pascal_format_qt.h"

WorkSpace_Events::WorkSpace_Events(QWidget* parent) :
    QTableView{parent},
    events{new QStandardItemModel(this)},
    eventButton{new Delegate_Events(parent)}
{
    fillModelString({
        {"client", ""},
        {"address", ""},
        {"state", ""},
        {"action", ""},
        {"mouse", ""}
    });

    events->setHeaderData(0, Qt::Horizontal, tr("Client ID"));
    events->setHeaderData(1, Qt::Horizontal, tr("Address"));
    events->setHeaderData(2, Qt::Horizontal, tr("Current state"));
    events->setHeaderData(3, Qt::Horizontal, tr("Action"));

    setModel(events);
    setItemDelegateForColumn(3, eventButton);
    setColumnHidden(4, true);
    events->removeRow(0);

    connect(this, SIGNAL(clicked(QModelIndex)), this, SLOT(onClicked(QModelIndex)));
    connect(this, SIGNAL(pressed(QModelIndex)), this, SLOT(onPressed(QModelIndex)));

}

/*Заполнение строки модели*/
void WorkSpace_Events::fillModelString(const QMap<QString, QString>& FillData)
{
    QString client = FillData.value("client");
    QString address = FillData.value("address");
    QString state = FillData.value("state");
    QString action = FillData.value("action");
    QString mouse = FillData.value("mouse");

    int newRowIdx = events->rowCount();
    events->setRowCount(newRowIdx + 1);
    events->setItem(newRowIdx, 0, new QStandardItem(client));
    events->setItem(newRowIdx, 1, new QStandardItem(address));
    events->setItem(newRowIdx, 2, new QStandardItem(state));
    events->setItem(newRowIdx, 3, new QStandardItem(action));
    events->setItem(newRowIdx, 4, new QStandardItem(mouse));

    QStandardItem* item0 = events->item(newRowIdx, 0);
    Qt::ItemFlags flags0 = item0->flags();
    item0->setFlags(flags0 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));
    QStandardItem* item1 = events->item(newRowIdx, 1);
    Qt::ItemFlags flags1 = item1->flags();
    item1->setFlags(flags1 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));
    QStandardItem* item2 = events->item(newRowIdx, 2);
    Qt::ItemFlags flags2 = item2->flags();
    item2->setFlags(flags2 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));
    QStandardItem* item3 = events->item(newRowIdx, 3);
    Qt::ItemFlags flags3 = item3->flags();
    item3->setFlags(flags3 & ~(Qt::ItemIsEditable | Qt::ItemIsSelectable));

}

/*Изменение признака щелчка мышью по кнопке, расположеной в заданной строке*/
void WorkSpace_Events::changeMouseState(const QModelIndex& Index, bool Value)
{
    QModelIndex mouse = events->index(Index.row(), 4);
    QString mouseValue = (Value) ? "true" : "false";
    events->setData(mouse, QVariant(mouseValue));
    emit events->dataChanged(Index, Index);
}

/*Обработчик щелчка кнопки включения/отключения канала*/
void WorkSpace_Events::onClicked(const QModelIndex& Index)
{
    changeMouseState(Index, false);
    QString currentState = Index.data().toString();
    QString newState = (currentState == "Start") ? "Stop" : "Start";
    events->setData(Index, QVariant(newState));
    emit activityChanged(events->index(Index.row(), 0).data().toString().toInt(), newState == "Stop");
}

/*Обработчик нажатия кнопки включения/отключения канала*/
void WorkSpace_Events::onPressed(const QModelIndex& Index)
{
    changeMouseState(Index, true);
}

/*Отображение информации о подключении нового клиента*/
void WorkSpace_Events::showNewClient(int ClientId, const QString& Address, bool IsActive)
{
    fillModelString({
        {"client", QString::number(ClientId)},
        {"address", Address},
        {"state", tr("Connected")},
        {"action", (IsActive) ? "Stop" : "Start"},
        {"mouse", "false"}
    });
}

/*Удаление сведений о клиенте из списка подключений*/
void WorkSpace_Events::removeClient(int ClientId)
{
    int clientIdx = -1;
    for (int i = 0; (i < events->rowCount()) && (clientIdx == -1); i++) {
        bool success = true;
        int id = events->index(i, 0).data().toString().toInt(&success);
        if (success && (id == ClientId)) clientIdx = i;
    }
    if (clientIdx >= 0) events->removeRow(clientIdx);
}
