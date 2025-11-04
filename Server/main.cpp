#include "server.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    OperateDb::getInstance().connect();
    Server::getInstance();
    return a.exec();
}
