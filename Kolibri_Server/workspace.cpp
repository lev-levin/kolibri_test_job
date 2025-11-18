#include "workspace.h"

WorkSpace::WorkSpace(QWidget* parent) :
    QTabWidget{parent},
    tabEvents{new WorkSpace_Events},
    tabMessages{new WorkSpace_Messages},
    tabLog{new WorkSpace_Log},
    tabSettings{new WorkSpace_Settings}
{
    addTab(tabEvents, tr("Events"));
    addTab(tabMessages, tr("Messages"));
    addTab(tabLog, tr("Log"));
    addTab(tabSettings, tr("Settings"));
}
