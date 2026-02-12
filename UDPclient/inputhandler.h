#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include <QObject>
#include <QThread>
#include <QTextStream>
#include <QDebug>
#include "message.h"
#include "udpclient.h"

class InputHandler : public QObject {
    Q_OBJECT
public:
    explicit InputHandler(QObject *parent = nullptr) : QObject(parent) {}

public slots:
    //funkcija za unos korisnickih poruka iz terminala prebacena u nit
    void getInputMessage() {
        QTextStream cin(stdin);
        while(true){
            qDebug() << "Enter your message (or 'exit'):";
            QString msg = cin.readLine(MAX_MESSAGE_LENGTH);
            if(msg == "exit"){
                emit exitRequested();
                break;
            }
            emit messageEntered(msg);
        }
    }

signals:
    void messageEntered(const QString &msg);
    void exitRequested();
};

#endif
