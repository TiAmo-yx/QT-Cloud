#include "clienttask.h"

#include <QTcpSocket>
#include <QThread>

ClientTask::ClientTask()
{

}

ClientTask::ClientTask(MyTcpSocket *socket):socket(socket)
{

}

void ClientTask::run()
{
    connect(socket,&QTcpSocket::readyRead,socket,&MyTcpSocket::recvMsg);
    connect(socket,&QTcpSocket::disconnected,socket,&MyTcpSocket::clientOffline);
    socket->moveToThread(QThread::currentThread());
}
