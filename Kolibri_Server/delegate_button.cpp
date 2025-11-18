#include "delegate_button.h"

Delegate_Button::Delegate_Button(QObject *parent) :
    QItemDelegate{parent}
{
}

/*Доступ к элементу модели данных, описывающему состояние работы с мышью*/
QModelIndex Delegate_Button::mouseStateIndex(const QModelIndex& DrawIndex) const
{
    return DrawIndex.model()->index(DrawIndex.row(), 4);
}

/*Отрисовка кнопки в нажатом состоянии*/
void Delegate_Button::paintPressed(QPainter* Painter, const QRect& Rect, const QString& Text) const
{
    Painter->setBrush(QBrush(Qt::GlobalColor::gray));
    Painter->drawRect(Rect);
    Painter->setPen(QPen{QBrush(Qt::GlobalColor::black), 1});
    Painter->drawLines(QList{
        QLine(Rect.left() + 1, Rect.top() + 1, Rect.right(), Rect.top() + 1),
        QLine(Rect.right(), Rect.top() + 1, Rect.right(), Rect.bottom() - 1)
    });
    Painter->setPen(QPen{QBrush(Qt::GlobalColor::black), 4});
    Painter->setFont(QFont("Kolibri"));
    QRect dstRect(Rect.left()+2, Rect.top() + 2, Rect.width(), Rect.height());
    Painter->drawText(dstRect, Qt::AlignCenter, Text);
}

/*Отрисовка кнопки в ненажатом состоянии*/
void Delegate_Button::paintReleased(QPainter* Painter, const QRect& Rect, const QString& Text) const
{
    Painter->setBrush(QBrush(Qt::GlobalColor::lightGray));
    Painter->drawRect(Rect);
    Painter->setPen(QPen{QBrush(Qt::GlobalColor::white), 1});
    Painter->drawLines(QList{
        QLine(Rect.left() + 1, Rect.top() + 1, Rect.right(), Rect.top() + 1),
        QLine(Rect.right(), Rect.top() + 1, Rect.right(), Rect.bottom() - 1)
    });
    Painter->setPen(QPen{QBrush(Qt::GlobalColor::black), 4});
    Painter->setFont(QFont("Kolibri"));
    Painter->drawText(Rect, Qt::AlignCenter, Text);
}

void Delegate_Button::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QString mouseValue = mouseStateIndex(index).data().toString();
    QString btnText = caption(index);
    if (mouseValue == "false") paintReleased(painter, option.rect, btnText);
        else paintPressed(painter, option.rect, btnText);
}

QSize Delegate_Button::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    return QSize(option.rect.size());
}
