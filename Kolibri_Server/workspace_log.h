#ifndef WORKSPACE_LOG_H
#define WORKSPACE_LOG_H

#include <QTableView>
#include <QStandardItemModel>

class WorkSpace_Log : public QTableView
{
    Q_OBJECT
public:
    WorkSpace_Log(QWidget* parent = nullptr);
private:
    QStandardItemModel* messages;                //отображаемая в таблице модель данных
    /*Заполнение строки модели*/
    void fillModelString(const QMap<QString, QString>& FillData);
public:
    /*Отображение записи лога, полученной от клиента*/
    void showLogData(int ClientId, const QString& LogMessage);
};

#endif // WORKSPACE_LOG_H
