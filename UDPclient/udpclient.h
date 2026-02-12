#ifndef UDPCLIENT_H
#define UDPCLIENT_H

#include <QObject>
#include <QUdpSocket>
#include <QDebug>

#define PORT 27000U  //Server slusa na PORT, klijent na PORT+1
#define MAX_MESSAGE_LENGTH 275

class UDPclient : public QObject
{
    Q_OBJECT

public:
    explicit UDPclient(QObject *parent = nullptr);

public slots:
    void processOutData(const QByteArray &data);
    void proccessIncData();
//novi signal
signals:
    void datagramReceived(const QByteArray &data);
private:
    QUdpSocket connectionSoc;

};

#endif // UDPCLIENT_H
