#include "udpclient.h"

UDPclient::UDPclient(QObject *parent) : QObject(parent)
{
    //Binding the socket
    //vezuje se za lokalni port, slusa dolazne UDP pakete na PORT+1, AnyIPv4 prima sa svih IP adresa
    bool ok = connectionSoc.bind(QHostAddress(QHostAddress::AnyIPv4), PORT+1);
    if(!ok){
        qDebug() << "Client bind failed!";
    }else{
        qDebug() << "Client bound to port" << PORT+1;
    }
    //reakcija na dolazak paketa
    //emituje signal readyRead, automatski se poziva slot processIncData
    //whenever a new datagram arrives, processIncData is called
    connect(&connectionSoc, SIGNAL(readyRead()), this, SLOT(proccessIncData()));
}

void UDPclient::processOutData(const QByteArray &data)//ovu funkciju poziva sliding window kada je poruka spremna za slanje
{
    qDebug() << "Sending datagram, size: "<<data.size();
    //Setting the out address for the datagram
    QHostAddress address = QHostAddress("127.0.0.1");

    qint64 bytesSent = connectionSoc.writeDatagram(data, address, PORT);

    if(bytesSent == -1){
        qDebug()<<"Failed to send datagram!";
    }else{
        qDebug() <<"Client sent" << bytesSent << "bytes: " <<data;
    }
}

void UDPclient::proccessIncData()
{
    while(connectionSoc.hasPendingDatagrams()){
        QByteArray datagram;
        QHostAddress sender;
        quint16 senderPort;

        datagram.resize(connectionSoc.pendingDatagramSize());

        qint64 bytesRead = connectionSoc.readDatagram(datagram.data(), datagram.size(), &sender, &senderPort);

        if(bytesRead == -1){
            qDebug() << "Error reading datagram";
            continue;
        }
        QString bufString = QString(datagram);
        qDebug() << "Message received from server: " << senderPort;
        //kada primi datagram emituje signal
        emit datagramReceived(datagram);
        // connectionSoc.close(); ne treba da zatvara soket posle jedne poruke
    }

}

