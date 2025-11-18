#include "delegate_messages.h"

Delegate_Messages::Delegate_Messages(QObject *parent) :
    QItemDelegate{parent}
{
}

/*Доступ к элементу модели данных, описывающему признак аварийного значения*/
QModelIndex Delegate_Messages::signalStateIndex(const QModelIndex &DrawIndex) const
{
    return DrawIndex.model()->index(DrawIndex.row(), 4);
}

void Delegate_Messages::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QRect dstRect = option.rect;
    dstRect.setLeft(dstRect.left() + 1);
    dstRect.setRight(dstRect.right() - 1);
    QString signalValue = signalStateIndex(index).data().toString();
    painter->setBrush((signalValue == "true") ? Qt::GlobalColor::red : Qt::GlobalColor::white);
    painter->drawRect(dstRect);
    painter->setFont(QFont("Kolibri"));
    int textPlacing = ((index.column() == 0) || (index.column() == 1)) ? Qt::AlignLeft : Qt::AlignRight;
    textPlacing |= Qt::AlignVCenter;
    painter->drawText(dstRect, textPlacing, index.data().toString());
}

QSize Delegate_Messages::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    return QSize(option.rect.size());
}
