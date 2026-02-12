#include "message.h"
#include <QDataStream>

QByteArray packMessage(const Message &msg){
    QByteArray data;        //stream koji se koristi samo za pisanje
    QDataStream out(&data, QIODevice::WriteOnly);
    //sve sto upisemo u out ce zavrsiti kao bajtovi u data
    //pretvara tipove u bajtove, cuva redosled
    out << (int)msg.type;
    out << msg.seqNum;
    out << msg.payload;

    return data;
}
Message unpackMessage(const QByteArray &data)
{
    QDataStream in(data);

    Message msg;
    int type;

    in >> type;
    msg.type = (MessageType)type;
    in >> msg.seqNum;
    in >> msg.payload;

    return msg;
}
