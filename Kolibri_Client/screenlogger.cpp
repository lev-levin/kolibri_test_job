#include "screenlogger.h"
#include <iostream>

ScreenLogger::ScreenLogger(QObject *parent)
    : QObject{parent}
{
}

/*Вывод заданного сообщения в окно терминала*/
void ScreenLogger::echo(const QString& Message) const
{
    std::cout<<Message.toStdString().c_str()<<std::endl;
}
