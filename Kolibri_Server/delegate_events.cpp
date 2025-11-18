#include "delegate_events.h"
#include "DWExtraItems/pascal_format_qt.h"

Delegate_Events::Delegate_Events(QObject *parent):
    Delegate_Button{parent}
{
}

/*Определение выводимой на кнопку надписи*/
QString Delegate_Events::caption(const QModelIndex& index) const
{
    return index.model()->index(index.row(), 3).data().toString();
}
