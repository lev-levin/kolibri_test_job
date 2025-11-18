#ifndef DELEGATE_EVENTS_H
#define DELEGATE_EVENTS_H

#include "delegate_button.h"

class Delegate_Events : public Delegate_Button
{
    Q_OBJECT
public:
    explicit Delegate_Events(QObject *parent = nullptr);
protected:
    /*Определение выводимой на кнопку надписи*/
    QString caption(const QModelIndex &index) const override;
};

#endif // DELEGATE_EVENTS_H
