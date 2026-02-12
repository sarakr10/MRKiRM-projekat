#ifndef SLIDINGWINDOW_H
#define SLIDINGWINDOW_H

#include <QObject>
#include <QTimer>
#include <QMap>
class UDPclient;
class SlidingWindow : public QObject
{
    Q_OBJECT

private:
    UDPclient *client;

    //int seqNumber;

    //parametri prozora:
    int windowSize;         //velicina prozora
    int base;               //seqNum prvog nepotvrdjenog paketa
    int nextSeqNum;         //sledeci seqNum koji moze da se posalje

    QMap<int, QByteArray> unconfirmedMessages;
    //key int seqNum, QByteArray values sadrzaji poslatih datagrama
    QTimer timer;

public: 
    //prosledjuje mu se pokazivac na klijenta kog koristi
    explicit SlidingWindow(UDPclient *client, int windowSize, QObject *parent = nullptr);
    void sendUserMessage(const QString &data); //funkcija koja ce se pozivati iz main-a

public slots:
    //slot za primanje ACK poruka
    void receiveACK(const QByteArray &datagram);

private slots:
    void onTimeout();

signals:
    void sendDatagram(const QByteArray &dataToSend);
};
#endif // SLIDINGWINDOW_H
