#include "slidingwindow.h"
#include "udpclient.h"
#include "message.h"
#include <QDebug>

//Konstruktor
SlidingWindow::SlidingWindow(UDPclient *client, int windowSize, QObject *parent):
    QObject(parent), client(client), windowSize(windowSize), base(0), nextSeqNum(0){
    QObject::connect(&timer, &QTimer::timeout, this, &SlidingWindow::onTimeout);
}

void SlidingWindow::sendUserMessage(const QString &data){
    qDebug()<<"User message received: "<<data;
    if(nextSeqNum >= base + windowSize){
        qDebug() << "Window full!" ;
        return;
    }
    Message msg;
    msg.type = MSG_DATA;
    msg.seqNum = nextSeqNum;
    msg.payload = data.toUtf8();
    // int seqNum = nextSeqNum++;
    // qDebug<<"Assigned seqNum: "<<seqNum;
    QByteArray dataToSend = packMessage(msg);
    unconfirmedMessages.insert(nextSeqNum, dataToSend); //dodaje poslatu poruku u bafer, kljuc je seqNum
    emit sendDatagram(dataToSend);

    if(base == nextSeqNum){
        timer.start(3000);
    }

    nextSeqNum++;
}

void SlidingWindow::receiveACK(const QByteArray &datagram){
    Message msg = unpackMessage(datagram);
    if(msg.type == MSG_ACK){
        qDebug() << "ACK received for datagram with sequence number: "<<msg.seqNum;
        qDebug() << "______________________________________________________________________________________";
        // emit ackReceived(msg.seqNum);
        unconfirmedMessages.remove(msg.seqNum); //poruka za koju je primljen ACK se brise iz bafera
        if(msg.seqNum == base){
            //ako je ACK stigao za najstariju nepotvrdjenu poruku, base se pomera
            //ako ne postoje nepotvrdjene poruke, petlja se zaustavlja ako je base==nextSeqNum
            while(!unconfirmedMessages.contains(base) && base<nextSeqNum){
                base++;     //trazi prvu poruku koja se nalazi u nepotvrdjenim porukama
                    //ali tako da base ne predje u jos nedodeljene seqNum
            }
        }
        if(base == nextSeqNum){
            timer.stop();
        }else if(!timer.isActive()){
            timer.start(3000);
        }

    }

}

void SlidingWindow::onTimeout(){
    qDebug() << "Timeout! ACK not received";
    timer.start(3000);
    for(int i = base; i<nextSeqNum; i++){
        if(unconfirmedMessages.contains(i)){
            emit sendDatagram(unconfirmedMessages.value(i));
        }
    }
}
