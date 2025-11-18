#include "dialogemptyclass.h"
#include "dialogauthclass.h"
#include "dialogactivityclass.h"
#include "dialognetmetricsclass.h"
#include "dialogdevstatusclass.h"
#include "dialoglogclass.h"
#include "dialogsettingsclass.h"
#include "dialogokclass.h"

#include "DWExtraItems/pascal_format_qt.h"

DialogEmptyClass::DialogEmptyClass() :
    DialogAbstractClass()
{
}

/*Создание диалога, соответствующего полученным данным*/
DialogAbstractClass* DialogEmptyClass::createDialog()
{
    Enum_RequestType reqType = getRequestType(
        getParameter("type").toString()
    );
    switch (reqType) {
        case reqAuth: return new DialogAuthClass(*this);
        case reqActivity: return new DialogActivityClass(*this);
        case reqNetMetrics: return new DialogNetMetricsClass(*this);
        case reqDevStatus: return new DialogDevStatusClass(*this);
        case reqLog: return new DialogLogClass(*this);
        case reqSettings: return new DialogSettingsClass(*this);
        case reqOK: return new DialogOkClass(*this);
        default: return nullptr;
    }
}
