/*Перечень идентификаторов настроечных параметров*/

#ifndef SUPPORTEDSETTINGS_H
#define SUPPORTEDSETTINGS_H

#include <QString>
#include <QVariantMap>

namespace settings {
    extern const QString band_width;
    extern const QString lost_packets;
    extern const QString cpu_usage;
    extern const QString memory_usage;
    QVariantMap emptySettings();
}

#endif // SUPPORTEDSETTINGS_H
