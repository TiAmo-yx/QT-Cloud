#include "mytcpsocket.h"
#include "mytcpserver.h"
#include "operatedb.h"
#include "protocol.h"

MyTcpSocket::MyTcpSocket()
{
    mh=new MsgHandler;
}

MyTcpSocket::~MyTcpSocket()
{
    delete mh;
}

void MyTcpSocket::sendMsg(PDU *pdu)
{
    if(pdu==NULL)return;
    this->write((char*)pdu,pdu->uiTotalLen);
    qDebug()<<"sendMsg pdu->uiTotalLen"<<pdu->uiTotalLen
              <<"pdu->uiMsgLen"<<pdu->uiMsgLen
              <<"pdu->uiType"<<pdu->uiType
              <<"pdu->caData"<<pdu->caData
              <<"pdu->caData+32"<<pdu->caData+32
              <<"pdu->caMsg"<<pdu->caMsg;
    free(pdu);
    pdu=NULL;
}

PDU *MyTcpSocket::readMsg()
{
    qDebug()<<"recvMsg 接收消息的长度"<<this->bytesAvailable();
    uint uiTotalLen=0;
    this->read((char*)&uiTotalLen,sizeof(uint));
    uint uiMsgLen=uiTotalLen-sizeof(PDU);
    PDU*pdu=mkPDU(uiMsgLen);
    this->read((char*)pdu+sizeof(uint),uiTotalLen-sizeof(uint));
    return pdu;
}

PDU *MyTcpSocket::handleMsg(PDU *pdu)
{
    qDebug()<<"recvMsg pdu->uiTotalLen"<<pdu->uiTotalLen
              <<"pdu->uiMsgLen"<<pdu->uiMsgLen
              <<"pdu->uiType"<<pdu->uiType
              <<"pdu->caData"<<pdu->caData
              <<"pdu->caData+32"<<pdu->caData+32
              <<"pdu->caMsg"<<pdu->caMsg;
    mh->pdu=pdu;
    PDU*respdu=NULL;
    switch (pdu->uiType)
    {
    case ENUM_TYPE_REGIST_REQUEST:
    {
        respdu=mh->regist();
        break;
    }
    case ENUM_TYPE_LOGIN_REQUEST:
    {
       respdu=mh->login(m_strLoginName);
       break;
    }
    case ENUM_TYPE_FIND_USER_REQUEST:
    {
       respdu=mh->findUser();
       break;
    }
    case ENUM_TYPE_ONLINE_USER_REQUEST:
    {
        respdu=mh->onlineUser();
        break;
    }
    case ENUM_TYPE_ADD_FRIEND_INIT_REQUEST:
    {
        respdu=mh->addFriendInit();
        break;
    }
    case ENUM_TYPE_ADD_FRIEND_AGREE_REQUEST:
    {
        respdu=mh->addFriendAgree();
        break;
    }
    case ENUM_TYPE_FLUSH_FRIEND_REQUEST:
    {
        respdu=mh->flushFriend();
        break;
    }
    case ENUM_TYPE_DEL_FRIEND_REQUEST:
    {
        respdu=mh->deleteFriend();
        break;
    }
    case ENUM_TYPE_CHAT_REQUEST:
    {
        respdu=mh->chat();
        break;
    }
    case ENUM_TYPE_MAKE_DIR_REQUEST:
    {
        respdu=mh->makeDir();
        break;
    }
    case ENUM_TYPE_FLUSHFILE_REQUEST:
    {
        respdu=mh->flushFile();
        break;
    }
    case ENUM_TYPE_MOVEFILE_REQUEST:
    {
        respdu=mh->moveFile();
        break;
    }
    case ENUM_TYPE_UPLOAD_FILE_INIT_REQUEST:
    {
        respdu=mh->udloadFileInit();
        break;
    }
    case ENUM_TYPE_UPLOAD_FILE_DATA_REQUEST:
    {
        respdu=mh->udloadFileData();
        break;
    }
    case ENUM_TYPE_SHAREFILE_REQUEST:
    {
        respdu=mh->shareFile();
        break;
    }
    case ENUM_TYPE_SHAREFILE_AGREE_REQUEST:
    {
        respdu=mh->shareFileAgree();
        break;
    }
    default:
        break;
    }

    return respdu;
}

void MyTcpSocket::recvMsg()
{
    QByteArray date=this->readAll();
    buffer.append(date);
    while(buffer.size()>=int(sizeof (PDU)))
    {
        PDU*pdu=(PDU*)buffer.data();
        if(buffer.size()<int(pdu->uiTotalLen))
        {
            break;
        }
        PDU*respdu=handleMsg(pdu);
        sendMsg(respdu);
        buffer.remove(0,pdu->uiTotalLen);
    }



}

void MyTcpSocket::clientOffline()
{
    OperateDb::getInstance().handleOffline(m_strLoginName.toStdString().c_str());
    MyTcpServer::getInstance().removeSocket(this);
}


