#include <QCoreApplication>
#include "screenlogger.h"
#include "serverconnector.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    ScreenLogger screenLogger;
    ServerConnector serverConnector;
    QObject::connect(&serverConnector, SIGNAL(logState(QString)), &screenLogger, SLOT(echo(QString)));

    return a.exec();
}
