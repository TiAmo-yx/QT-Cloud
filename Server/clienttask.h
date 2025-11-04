#ifndef CLIENTTASK_H
#define CLIENTTASK_H

#include "mytcpsocket.h"

#include <QObject>
#include <QRunnable>

class ClientTask : public QObject,public QRunnable
{
    Q_OBJECT
public:
    explicit ClientTask();
    ClientTask(MyTcpSocket*socket);
    MyTcpSocket *socket;
    void run() override;
signals:

};

#endif // CLIENTTASK_H
