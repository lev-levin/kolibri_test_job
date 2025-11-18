#ifndef DELEGATE_MESSAGES_H
#define DELEGATE_MESSAGES_H

#include <QItemDelegate>
#include <QPainter>

class Delegate_Messages : public QItemDelegate
{
    Q_OBJECT
public:
    explicit Delegate_Messages(QObject *parent = nullptr);
private:
    /*Доступ к элементу модели данных, описывающему признак аварийного значения*/
    QModelIndex signalStateIndex(const QModelIndex &DrawIndex) const;
public:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const;
};

#endif // DELEGATE_MESSAGES_H
