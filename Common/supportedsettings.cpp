#include "supportedsettings.h"

const QString settings::band_width = "settings.band_width";
const QString settings::lost_packets = "settings.lost_packets";
const QString settings::cpu_usage = "settings.cpu_usage";
const QString settings::memory_usage = "settings.memory_usage";

QVariantMap settings::emptySettings()
{
    return {
        {settings::band_width, QVariant(-1)},
        {settings::lost_packets, QVariant(-1.0)},
        {settings::cpu_usage, QVariant(-1)},
        {settings::memory_usage, QVariant(-1)}
    };
}
