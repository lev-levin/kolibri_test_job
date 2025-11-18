#ifndef DIALOGSETTINGSCLASS_H
#define DIALOGSETTINGSCLASS_H

#include "dialogabstractclass.h"

class DialogSettingsClass : public DialogAbstractClass
{
public:
    DialogSettingsClass();
    DialogSettingsClass(const DialogAbstractClass& Other);
protected:
    /*Тип обслуживаемого запроса*/
    Enum_RequestType abstRequestType() const override { return reqSettings; }
public:
    /*Установка списка значений настроек*/
    void setSettings(const QVariantMap Settings);
    /*Чтение минимально допустимого значения пропускной способности сети*/
    int minBandWidth() const;
    /*Чтение максимально допустимого значения потерянных пакетов*/
    double maxLostPackets() const;
    /*Чтение максимально допустимого процента использования ЦПУ*/
    int maxCpuUsage() const;
    /*Чтение максимально допустимого процента использования памяти*/
    int maxMemoryUsage() const;
};

#endif // DIALOGSETTINGSCLASS_H
