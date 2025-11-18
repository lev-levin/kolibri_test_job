#ifndef WORKSPACE_H
#define WORKSPACE_H

#include <QTabWidget>
#include "workspace_events.h"
#include "workspace_messages.h"
#include "workspace_log.h"
#include "workspace_settings.h"

class WorkSpace : public QTabWidget
{
    Q_OBJECT
public:
    WorkSpace(QWidget* parent = nullptr);
private:
    WorkSpace_Events* tabEvents;                 //вкладка для отображения событий подключения/отключения клиентов
    WorkSpace_Messages* tabMessages;             //вкладка для отображения сообщений от клиентов
    WorkSpace_Log* tabLog;                       //вкладка для отображения записей лога
    WorkSpace_Settings* tabSettings;             //вкладка для выполнения настроек клиентов
public:
    /*Доступ к вкладке отображения событий подключения/отключения клиентов*/
    WorkSpace_Events* events() { return tabEvents; }
    /*Доступ к вкладке отображения сообщений от клиентов*/
    WorkSpace_Messages* messages() { return tabMessages; }
    /*Доступ к вкладке отображения записей лога*/
    WorkSpace_Log* log() { return tabLog; }
    /*Доступ к вкладке настроек клиентов*/
    WorkSpace_Settings* settings() { return tabSettings; }
};

#endif // WORKSPACE_H
