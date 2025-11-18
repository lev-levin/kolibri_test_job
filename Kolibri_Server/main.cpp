#include <QApplication>
#include "communicator.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Communicator server;
    server.start();
    int result = a.exec();

    return result;
}
