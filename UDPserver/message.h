#ifndef MESSAGE_H
#define MESSAGE_H
#include <QByteArray>

enum MessageType{ MSG_DATA, MSG_ACK};

struct Message{
    MessageType type;
    int seqNum;
    QByteArray payload; //samo za DATA tip poruka
};
QByteArray packMessage(const Message &msg);
Message unpackMessage(const QByteArray &data);

#endif // MESSAGE_H
