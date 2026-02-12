#ifndef UDPSERVER_H
#define UDPSERVER_H

#include <QObject>
#include <QUdpSocket>
#include <QDebug>

#define MAX_MESSAGE_LENGTH 256

#define PORT 27000U

class UDPserver : public QObject
{
    Q_OBJECT

public:
    explicit UDPserver(QObject *parent = nullptr);

public slots:
    void proccessIncData();
    void proccessOutData(QByteArray, QHostAddress, quint16);

signals:
    void receivedMessage(QByteArray, QHostAddress, quint16);

private:
    QUdpSocket connectionSoc;
};

#endif // UDPSERVER_H
