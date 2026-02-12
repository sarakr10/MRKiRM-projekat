#include <QCoreApplication>
#include "udpclient.h"
#include "slidingwindow.h"
#include "networksimulator.h"
#include "inputhandler.h"
#include <QThread>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    int windowSize = 3; //default ako nije poslato kao argument

    if(argc > 1){
        windowSize = QString(argv[1]).toInt();
    }
    // For input from console
    //QTextStream cin(stdin);

    UDPclient client;
    SlidingWindow sw(&client, windowSize);
    NetworkSimulator ns(0.3);
    QThread *inputThread = new QThread;
    InputHandler *handler = new InputHandler;   //u handler prebacena funkcija za primanje unosa sa terminala
    handler->moveToThread(inputThread);

    //POVEZIVANJE SIGNALA U SLUCAJU KADA NEMA SIMULACIJE GUBITAKA
    //QObject::connect(&sw, &SlidingWindow::sendDatagram, &client, &UDPclient::processOutData);
    //QObject::connect(&client, &UDPclient::datagramReceived, &sw, &SlidingWindow::receiveACK);

    //QThread emituje signal started kada zapocne izvrsavanje, poziva funkciju za obradu inputa
    QObject::connect(inputThread, &QThread::started, handler, &InputHandler::getInputMessage);
    //handler emituje signal kada se unese poruka sa sadrzajem te poruke, poziva se obrada u klizecem prozoru
    QObject::connect(handler, &InputHandler::messageEntered, &sw, &SlidingWindow::sendUserMessage);
    //handler emituje signal kada se unese 'exit' poruka, prekida nit
    QObject::connect(handler, &InputHandler::exitRequested, inputThread, &QThread::quit);
    //handler emituje signal kada se unese 'exit' poruka, govorimo aplikaciji da se gasi
    QObject::connect(handler, &InputHandler::exitRequested, &a, &QCoreApplication::quit);

    //signali za simulaciju gubitka poruka koje klijent salje
    QObject::connect(&sw, &SlidingWindow::sendDatagram, &ns, &NetworkSimulator::processOutgoing);
    QObject::connect(&ns, &NetworkSimulator::packetReadyForUDP, &client, &UDPclient::processOutData);
    //signali za simulaciju gubitka poruka koje klijent prima
    QObject::connect(&client, &UDPclient::datagramReceived, &ns, &NetworkSimulator::processIncoming);
    QObject::connect(&ns, &NetworkSimulator::packetReadyForSW, &sw, &SlidingWindow::receiveACK);
    inputThread->start();

    return a.exec();
}
