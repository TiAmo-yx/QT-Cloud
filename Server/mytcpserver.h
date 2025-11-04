#ifndef MYTCPSERVER_H
#define MYTCPSERVER_H
#include<QDebug>
#include <QObject>
#include <QTcpServer>
#include <QThreadPool>
#include"mytcpsocket.h"
class MyTcpServer : public QTcpServer
{
    Q_OBJECT
public:
    static MyTcpServer &getInstance();
    void removeSocket(MyTcpSocket*mysocket);
    void resend(QString strTarName,PDU*pdu);
private:
    MyTcpServer();
    MyTcpServer(const MyTcpServer&a)=delete ;
    MyTcpServer &operator=(const MyTcpServer&)=delete ;
    void incomingConnection(qintptr handle) override;
    QList<MyTcpSocket*> m_tcpSocketList;
    QThreadPool threadPool;
};

#endif // MYTCPSERVER_H
