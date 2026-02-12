#include <QCoreApplication>

#include "udpserver.h"
#include "receiveHandler.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    UDPserver server;
    receiveHandler handler;
    QObject::connect(&server, &UDPserver::receivedMessage, &handler, &receiveHandler::processDatagram);
    QObject::connect(&handler, &receiveHandler::sendACK, &server, &UDPserver::proccessOutData);
    return a.exec();
}
