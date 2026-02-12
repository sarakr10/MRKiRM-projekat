#ifndef RECEIVEHANDLER_H
#define RECEIVEHANDLER_H
#include "message.h"
#include <QObject>
#include <QUdpSocket>
#include <QDebug>
#include <QThread>
class receiveHandler : public QObject{
    Q_OBJECT
public:
    explicit receiveHandler(QObject *parent = nullptr) : QObject(parent) {}
public slots:
    void processDatagram(QByteArray datagram, QHostAddress sender, quint16 senderPort){
        Message msg = unpackMessage(datagram);

        if(msg.type == MSG_DATA){
            qDebug() << "------ Data received ------";
            qDebug() << "Sequence number: " <<msg.seqNum;
            qDebug() << "Payload: " << msg.payload;

            //slanje ACK poruke za taj datagram
            Message ack;
            ack.type = MSG_ACK;
            ack.seqNum = msg.seqNum;

            QByteArray ackData = packMessage(ack);

            emit sendACK(ackData, sender, senderPort);
        }
    }

signals:
    void sendACK(QByteArray ackData, QHostAddress adress, quint16 port);
};


#endif // RECEIVEHANDLER_H
