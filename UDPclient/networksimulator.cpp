#include "networksimulator.h"
#include <QDebug>

NetworkSimulator::NetworkSimulator(double lossProbability, QObject *parent) : QObject(parent), lossProbability(lossProbability){
    qDebug() << "------ Loss probability: " << lossProbability;
}

void NetworkSimulator::processOutgoing(const QByteArray &data){
    double r = QRandomGenerator::global()->generateDouble();
    if(r < lossProbability){
        qDebug() << "Departing packet LOST";
        return;
    }else{
        emit packetReadyForUDP(data);
    }
}

void NetworkSimulator::processIncoming(const QByteArray &data){
     double r = QRandomGenerator::global()->generateDouble();
    if(r < lossProbability){
        qDebug() << "Arriving ACK packet LOST";
        return;
    }else{
        emit packetReadyForSW(data);
    }
}
