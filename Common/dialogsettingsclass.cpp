#include "dialogsettingsclass.h"
#include "supportedsettings.h"
#include "pascal_format.h"
#include "DWExtraItems/pascal_format_qt.h"

DialogSettingsClass::DialogSettingsClass() :
    DialogAbstractClass()
{
}

DialogSettingsClass::DialogSettingsClass(const DialogAbstractClass& Other) :
    DialogAbstractClass(Other)
{
}

/*Установка списка значений настроек*/
void DialogSettingsClass::setSettings(const QVariantMap Settings)
{
    auto settingsBegin = Settings.begin();
    auto settingsEnd = Settings.end();
    for (auto i = settingsBegin; i != settingsEnd; i++) {
        setParameter(i.key(), i.value());
    }
}

/*Чтение минимально допустимого значения пропускной способности сети*/
int DialogSettingsClass::minBandWidth() const
{
    QString paramName = settings::band_width;
    return (parameterExists(paramName)) ? getParameter(paramName).toInt() : -1;
}

/*Чтение максимально допустимого значения потерянных пакетов*/
double DialogSettingsClass::maxLostPackets() const
{
    QString paramName = settings::lost_packets;
    return (parameterExists(paramName)) ? getParameter(paramName).toDouble() : -1.0;
}

/*Чтение максимально допустимого процента использования ЦПУ*/
int DialogSettingsClass::maxCpuUsage() const
{
    QString paramName = settings::cpu_usage;
    return (parameterExists(paramName)) ? getParameter(paramName).toInt() : -1;
}

/*Чтение максимально допустимого процента использования памяти*/
int DialogSettingsClass::maxMemoryUsage() const
{
    QString paramName = settings::memory_usage;
    return (parameterExists(paramName)) ? getParameter(paramName).toInt() : -1;
}
