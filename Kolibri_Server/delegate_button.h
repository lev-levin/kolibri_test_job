#ifndef DELEGATE_BUTTON_H
#define DELEGATE_BUTTON_H

#include <QItemDelegate>
#include <QPainter>

class Delegate_Button : public QItemDelegate
{
public:
    explicit Delegate_Button(QObject *parent = nullptr);
    ~Delegate_Button() {}
private:
    /*Доступ к элементу модели данных, описывающему состояние работы с мышью*/
    QModelIndex mouseStateIndex(const QModelIndex &DrawIndex) const;
    /*Отрисовка кнопки в нажатом состоянии*/
    void paintPressed(QPainter* Painter, const QRect& Rect, const QString& Text) const;
    /*Отрисовка кнопки в ненажатом состоянии*/
    void paintReleased(QPainter* Painter, const QRect& Rect, const QString& Text) const;
protected:
    /*Определение выводимой на кнопку надписи*/
    virtual QString caption(const QModelIndex &index) const = 0;
public:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

#endif // DELEGATE_BUTTON_H
