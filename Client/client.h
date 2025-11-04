#ifndef CLIENT_H
#define CLIENT_H

#include "protocol.h"
#include "reshandler.h"

#include <QWidget>
#include<QTcpSocket>
QT_BEGIN_NAMESPACE
namespace Ui { class Client; }
QT_END_NAMESPACE

class Client : public QWidget
{
    Q_OBJECT

public:

    ~Client();
    void loading();
    QString m_strIP;
    quint16 m_usPort;
    QString m_strLoginName;
    QString m_strRootPath;
    QTcpSocket socket;
    ResHandler *rh;
    QByteArray buffer;
    void connectShow();
    void recvMsg();
    void sendMsg(PDU*pdu);
    PDU* readMsg();
    void resHandler(PDU*pdu);
    static Client & getinstance();


private slots:
    void on_regist_PB_clicked();

    void on_login_PB_clicked();

private:
    Ui::Client *ui;
    Client(QWidget *parent = nullptr);
    Client(const Client &instance)=delete ;
    Client&operator=(const Client&)=delete ;

};
#endif // CLIENT_H
