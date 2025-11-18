#ifndef WORKSPACE_EVENTS_H
#define WORKSPACE_EVENTS_H

#include <QTableView>
#include <QStandardItemModel>
#include "delegate_events.h"

class WorkSpace_Events : public QTableView
{
    Q_OBJECT
public:
    WorkSpace_Events(QWidget* parent = nullptr);
private:
    QStandardItemModel* events;                  //отображаемая в таблице модель данных
    Delegate_Events* eventButton;                //делегат, выполняющий отрисовку кнопки пуска/останова клиентов
    /*Заполнение строки модели*/
    void fillModelString(const QMap<QString, QString>& FillData);
    /*Изменение признака щелчка мышью по кнопке, расположеной в заданной строке*/
    void changeMouseState(const QModelIndex& Index, bool Value);
private slots:
    /*Обработчик щелчка кнопки включения/отключения канала*/
    void onClicked(const QModelIndex& Index);
    /*Обработчик нажатия кнопки включения/отключения канала*/
    void onPressed(const QModelIndex& Index);
public:
    /*Отображение информации о подключении нового клиента*/
    void showNewClient(int ClientId, const QString& Address, bool IsActive);
    /*Удаление сведений о клиенте из списка подключений*/
    void removeClient(int ClientId);
signals:
    /*Извещение об изменении признака запуска/останова клиента*/
    void activityChanged(int ConnectionId, bool IsActive);
};

#endif // WORKSPACE_EVENTS_H
