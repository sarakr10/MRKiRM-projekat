#include "udpserver.h"
#include "message.h"

UDPserver::UDPserver(QObject *parent) : QObject(parent)
{
    //example of how to check if a socket is succesfully bound
    if(connectionSoc.bind(QHostAddress(QHostAddress::AnyIPv4), PORT))
    {
        qDebug() << "Socket bound.";
    }else{
        qDebug() << "Socket bind failed.";
    }

    //whenever a new datagram arrives, processIncData is called
    connect(&connectionSoc, SIGNAL(readyRead()), this, SLOT(proccessIncData()));

    //when processingDone is emited, processOutData is called
   // connect(this, SIGNAL(proccessingDone(QString)), this, SLOT(proccessOutData(QString)));
}

void UDPserver::proccessIncData(){
    while(connectionSoc.hasPendingDatagrams()){
        QByteArray datagram;
        datagram.resize(connectionSoc.pendingDatagramSize());
        QHostAddress sender;
        quint16 senderPort;
        connectionSoc.readDatagram(datagram.data(), datagram.size(), &sender, &senderPort);
        emit receivedMessage(datagram, sender, senderPort);


    }
}


void UDPserver::proccessOutData(QByteArray bufString, QHostAddress address, quint16 port)
{
    qDebug() << "Sending message...";
    qDebug() << bufString;
    //Setting the out address for the datagram
   // QHostAddress address = QHostAddress("127.0.0.1");
    //Sending the datagram
    connectionSoc.writeDatagram(bufString, address, port);
}
