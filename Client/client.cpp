#include "client.h"
#include "protocol.h"
#include "ui_client.h"
#include"index.h"
#include <QFile>
#include <QDebug>
#include <QHostAddress>
#include <QMessageBox>
Client::Client(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Client)
{
    ui->setupUi(this);
    rh=new ResHandler;
    loading();
    connect(&socket,&QTcpSocket::connected,this,&Client::connectShow);
    connect(&socket,&QTcpSocket::readyRead,this,&Client::recvMsg);
    socket.connectToHost(QHostAddress(m_strIP),m_usPort);
}

void Client::recvMsg()
{

    QByteArray date=socket.readAll();
    buffer.append(date);
    while(buffer.size()>=int(sizeof (PDU)))
    {
        PDU*pdu=(PDU*)buffer.data();
        if(buffer.size()<int(pdu->uiTotalLen))
        {
            break;
        }
        resHandler(pdu);
        buffer.remove(0,pdu->uiTotalLen);
    }
}

void Client::sendMsg(PDU *pdu)
{
    socket.write((char*)pdu,pdu->uiTotalLen);
    qDebug()<<"sendMsg pdu->uiTotalLen"<<pdu->uiTotalLen
              <<"pdu->uiMsgLen"<<pdu->uiMsgLen
              <<"pdu->uiType"<<pdu->uiType
              <<"pdu->caData"<<pdu->caData
              <<"pdu->caData+32"<<pdu->caData+32
              <<"pdu->caMsg"<<pdu->caMsg;
    free(pdu);
    pdu=NULL;
}

PDU *Client::readMsg()
{
    qDebug()<<"read 接收消息的长度"<<socket.bytesAvailable();
    uint uiTotalLen=0;
    socket.read((char*)&uiTotalLen,sizeof(uint));
    uint uiMsgLen=uiTotalLen-sizeof(PDU);
    PDU*pdu=mkPDU(uiMsgLen);
    socket.read((char*)pdu+sizeof(uint),uiTotalLen-sizeof(uint));
    return pdu;
}

void Client::resHandler(PDU *pdu)
{
    qDebug()<<"resHandler pdu->uiTotalLen"<<pdu->uiTotalLen
              <<"pdu->uiMsgLen"<<pdu->uiMsgLen
              <<"pdu->uiType"<<pdu->uiType
              <<"pdu->caData"<<pdu->caData
              <<"pdu->caData+32"<<pdu->caData+32
              <<"pdu->caMsg"<<pdu->caMsg;
    rh->pdu=pdu;
    switch (pdu->uiType)
    {
    case ENUM_TYPE_REGIST_RESPOND:
    {
       rh->regist();
       break;
    }
    case ENUM_TYPE_LOGIN_RESPOND:
    {
       rh->login();
       break;
    }
    case ENUM_TYPE_FIND_USER_RESPOND:
    {
       rh->findUser();
       break;
    }
    case ENUM_TYPE_ONLINE_USER_RESPOND:
    {
        rh->onlineUser();
        break;
    }
    case ENUM_TYPE_ADD_FRIEND_INIT_RESPOND:
    {
        rh->addFriendInit();
        break;
    }
    case ENUM_TYPE_ADD_FRIEND_INIT_RESEND:
    {
        rh->addFriendResend();
        break;
    }
    case ENUM_TYPE_ADD_FRIEND_AGREE_RESPOND:
    {
        rh->addFriendAgree();
        break;
    }
    case ENUM_TYPE_FLUSH_FRIEND_RESPOND:
    {
        rh->flushFriend();
        break;
    }
    case ENUM_TYPE_DEL_FRIEND_RESPOND:
    {
        rh->deleteFriend();
        break;
    }
    case ENUM_TYPE_CHAT_RESEND:
    {
        rh->chat();
        break;
    }
    case ENUM_TYPE_MAKE_DIR_RESPOND:
    {
        rh->makeDir();
        break;
    }
    case ENUM_TYPE_FLUSHFILE_RESPOND:
    {
        rh->flushFile();
        break;
    }
    case ENUM_TYPE_MOVEFILE_RESPOND:
    {
        rh->moveFile();
        break;
    }
    case ENUM_TYPE_UPLOAD_FILE_INIT_RESPOND:
    {
        rh->updateFileInit();
        break;
    }
    case ENUM_TYPE_UPLOAD_FILE_DATA_RESPOND:
    {
        rh->updateFile();
        break;
    }
    case ENUM_TYPE_SHAREFILE_REQUEST:
    {
        rh->shareFileResend();
        break;
    }
    case ENUM_TYPE_SHAREFILE_AGREE_RESPOND:
    {
        rh->shareFileAgree();
        break;
    }
    default:
        break;
    }
}

Client::~Client()
{
    delete ui;
    delete rh;
}

void Client::loading()
{
    QFile file(":/client.config");
    if(file.open(QIODevice::ReadOnly))
    {
        QString strdata=QString(file.readAll());
        qDebug()<<"strdata"<<strdata;
        QStringList strlist= strdata.split("\r\n");
        m_strIP=strlist[0];
        m_usPort=strlist[1].toUShort();
        m_strRootPath=strlist[2];
        qDebug()<<"IP"<<m_strIP<<" "<<"port"<<m_usPort<<"m_strRootPath"<<m_strRootPath;
        file.close();
    }
    else
    {
        qDebug()<<"打开文件失败！";
    }
}

void Client::connectShow()
{
    qDebug()<<"连接服务器成功！";
}

Client &Client::getinstance()
{
    static Client instance;
    return instance;
}


//void Client::on_pushButton_clicked()
//{
//    QString strMsg=ui->lineEdit->text();
//    if(strMsg.isEmpty())
//    {
//        return;
//    }
//    PDU *pdu=mkPDU(strMsg.toStdString().size());//可能有中文，所以通过toStdString()转化为标准字符串
//    memcpy(pdu->caMsg,strMsg.toStdString().c_str(),strMsg.toStdString().size());
//    pdu->uiType=ENUM_TYPE_REGIST_REQUEST;
//    socket.write((char*)pdu,pdu->uiTotalLen);
//    qDebug()<<"pdu->uiTotalLen"<<pdu->uiTotalLen
//              <<"pdu->uiMsgLen"<<pdu->uiMsgLen
//              <<"pdu->uiType"<<pdu->uiType
//              <<"pdu->caData"<<pdu->caData
//              <<"pdu->caData+32"<<pdu->caData+32
//              <<"pdu->caMsg"<<pdu->caMsg;
//    free(pdu);
//    pdu=NULL;
//}

void Client::on_regist_PB_clicked()
{
    QString strname=ui->name_LE->text();
    QString strpwd=ui->pwd_LE->text();
    if(strname.toStdString().size()==0||strname.toStdString().size()>=32
            ||strpwd.toStdString().size()==0||strpwd.toStdString().size()>=32)
    {
        qDebug()<<"用户输入的用户名或密码长度不合理！";
        return;
    }
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_REGIST_REQUEST;
    memcpy(pdu->caData,strname.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strpwd.toStdString().c_str(),32);
    sendMsg(pdu);
}

void Client::on_login_PB_clicked()
{
    QString strname=ui->name_LE->text();
    QString strpwd=ui->pwd_LE->text();
    if(strname.toStdString().size()==0||strname.toStdString().size()>=32
            ||strpwd.toStdString().size()==0||strpwd.toStdString().size()>=32)
    {
        qDebug()<<"用户输入的用户名或密码错误！";
        return;
    }
    m_strLoginName=strname;
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_LOGIN_REQUEST;
    memcpy(pdu->caData,strname.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strpwd.toStdString().c_str(),32);
    sendMsg(pdu);
}
