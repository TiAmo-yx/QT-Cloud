#ifndef MYTCPSOCKET_H
#define MYTCPSOCKET_H

#include "protocol.h"
#include"msghandler.h"
#include <QObject>
#include <QTcpSocket>

class MyTcpSocket : public QTcpSocket
{
    Q_OBJECT
public:
    MyTcpSocket();
    ~MyTcpSocket();
    QString m_strLoginName;
    QByteArray buffer;
    void sendMsg(PDU*pdu);
    PDU*readMsg();
    PDU*handleMsg(PDU*pdu);
    MsgHandler *mh;
public slots:
    void recvMsg();
    void clientOffline();
};


#endif // MYTCPSOCKET_H
