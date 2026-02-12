#ifndef NETWORKSIMULATOR_H
#define NETWORKSIMULATOR_H

#include <QObject>
#include <QRandomGenerator>
#include <QTimer>
#include <QDebug>

class NetworkSimulator : public QObject{
    Q_OBJECT
public:
    explicit NetworkSimulator(double lossProbability = 0.0, QObject *parent = nullptr);
public slots:
    void processOutgoing(const QByteArray &data);
    void processIncoming(const QByteArray &data);

signals:
    void packetReadyForUDP(const QByteArray &data);
    void packetReadyForSW(const QByteArray &data);
private:
    double lossProbability;
};

#endif // NETWORKSIMULATOR_H
