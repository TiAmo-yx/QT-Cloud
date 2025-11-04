#include "client.h"
#include"index.h"
#include <QApplication>

//typedef struct ABC
//{
//    int a;
//    int b;
//    char c[];
//}ABC;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Client::getinstance().show();
//    qDebug()<<sizeof (ABC);
//    ABC* abc=(ABC*)malloc(sizeof (ABC)+12);
//    abc->a=4;
//    abc->b=5;
//    memcpy(abc->c,"hello world",12);
//    qDebug()<<"a"<<abc->a<<"b"<<abc->b<<"c"<<abc->c;
//    qDebug()<<sizeof (abc);
    return a.exec();
}
