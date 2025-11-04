#include "msghandler.h"
#include "mytcpsocket.h"
#include "operatedb.h"
#include<QString>
#include<QDebug>
#include <QDir>
#include "mytcpserver.h"
#include"server.h"
MsgHandler::MsgHandler()
{

}

PDU* MsgHandler::regist()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32]={'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    qDebug()<<"caName"<<caName<<"caPwd"<<caPwd;
    bool ret=OperateDb::getInstance().handleRegist(caName,caPwd);
    qDebug()<<"regist ret"<<ret;
    if(ret)
    {
        QDir dir;
        dir.mkdir(QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(caName));
        qDebug()<<"regist 创建用户目录 "<<QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(caName);
    }
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_REGIST_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    return respdu;
}

PDU* MsgHandler::login(QString &m_strLoginName)
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32]={'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    qDebug()<<"caName"<<caName<<"caPwd"<<caPwd;
    bool ret=OperateDb::getInstance().handleLogin(caName,caPwd);
     qDebug()<<"login ret"<<ret;
     if(ret)
     {

         m_strLoginName=caName;
     }
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_LOGIN_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    return respdu;
}

PDU *MsgHandler::findUser()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    int ret=OperateDb::getInstance().handleFindUser(caName);
    qDebug()<<"findUser ret"<<ret;
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_FIND_USER_RESPOND;
    memcpy(respdu->caData,caName,32);
    memcpy(respdu->caData+32,&ret,sizeof (int));
    return respdu;
}

PDU *MsgHandler::onlineUser()
{
    QStringList userList=OperateDb::getInstance().handleOnlineUser();
    uint uiMsgLen=32*userList.size();
    PDU *respdu=mkPDU(uiMsgLen);
    qDebug()<<"onlineUser userList size"<<userList.size();
    respdu->uiType=ENUM_TYPE_ONLINE_USER_RESPOND;
    for(int i=0;i<userList.size();i++)
    {
        qDebug()<<"onlineUser userList[i]"<<userList[i];
        memcpy(respdu->caMsg+32*i,userList[i].toStdString().c_str(),32);
    }
    return respdu;
}

PDU *MsgHandler::addFriendInit()
{
    char caCurName[32]={'\0'};
    char caTarName[32]={'\0'};
    memcpy(caCurName,pdu->caData,32);
    memcpy(caTarName,pdu->caData+32,32);
    int ret=OperateDb::getInstance().handleAddFriend(caCurName,caTarName);
    if(ret==1)
    {
        pdu->uiType=ENUM_TYPE_ADD_FRIEND_INIT_RESEND;
        MyTcpServer::getInstance().resend(caTarName,pdu);
        return NULL;
    }
    else
    {
        PDU*respdu=mkPDU();
        respdu->uiType=ENUM_TYPE_ADD_FRIEND_INIT_RESPOND;
        memcpy(respdu->caData,&ret,sizeof (int));
        return respdu;
    }
}

PDU *MsgHandler::addFriendAgree()
{
    char caCurName[32]={'\0'};
    char caTarName[32]={'\0'};
    memcpy(caCurName,pdu->caData,32);
    memcpy(caTarName,pdu->caData+32,32);
    bool ret=OperateDb::getInstance().handleAddFriendAgree(caCurName,caTarName);
    qDebug()<<"addFriendAgree ret"<<ret;
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_ADD_FRIEND_AGREE_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    MyTcpServer::getInstance().resend(caCurName,respdu);
    return respdu;
}

PDU *MsgHandler::flushFriend()
{
    char strName[32]={'\0'};
    memcpy(strName,pdu->caData,32);
    QStringList userList=OperateDb::getInstance().handleFlushUser(strName);
    uint uiMsgLen=userList.size()*32;
    qDebug()<<"flushFriend userList size"<<userList.size();
    PDU*respdu=mkPDU(uiMsgLen);
    respdu->uiType=ENUM_TYPE_FLUSH_FRIEND_RESPOND;
    for(int i=0;i<userList.size();i++)
    {
        qDebug()<<"flushFriend userList[i]"<<userList[i];
        memcpy(respdu->caMsg+32*i,userList[i].toStdString().c_str(),32);
    }
    return respdu;
}

PDU *MsgHandler::deleteFriend()
{
    char caCurName[32]={'\0'};
    char caTarName[32]={'\0'};
    memcpy(caCurName,pdu->caData,32);
    memcpy(caTarName,pdu->caData+32,32);
    bool ret=OperateDb::getInstance().handleDeleteFriend(caCurName,caTarName);
    qDebug()<<"deleteFriend ret"<<ret;
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_DEL_FRIEND_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    return respdu;
}

PDU *MsgHandler::chat()
{
    char caTarName[32]={'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    pdu->uiType=ENUM_TYPE_CHAT_RESEND;
    MyTcpServer::getInstance().resend(caTarName,pdu);
    return NULL;
}

PDU *MsgHandler::makeDir()
{
    QDir dir;
    qDebug()<<"makeDir pdu caMsg"<<pdu->caMsg;
    bool ret=dir.mkdir(QString("%1/%2").arg(pdu->caMsg).arg(pdu->caData));
    qDebug()<<"makeDir 文件路径 "<<QString("%1/%2").arg(pdu->caMsg).arg(pdu->caData);
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_MAKE_DIR_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    return respdu;
}

PDU *MsgHandler::flushFile()
{
    QDir dir(pdu->caMsg);
    QFileInfoList infolist=dir.entryInfoList();
    PDU*respdu=mkPDU((infolist.size()-2)*sizeof (FileInfo));
    respdu->uiType=ENUM_TYPE_FLUSHFILE_RESPOND;
    for(int i=0,j=0;i<infolist.size();i++)
    {
        QString strFileName=infolist[i].fileName();
        if(strFileName=="."||strFileName=="..")
        {
            continue;
        }
        FileInfo* pFileInfo=(FileInfo*)respdu->caMsg+j++;
        memcpy(pFileInfo->caName,strFileName.toStdString().c_str(),32);
        if(infolist[i].isDir())
        {
            pFileInfo->iType=0;
        }
        else
        {
             pFileInfo->iType=1;
        }
        qDebug()<<"flushFile pFileInfo->caName"<<pFileInfo->caName<<"pFileInfo->iType"<<pFileInfo->iType;
    }
    return respdu;
}

PDU *MsgHandler::moveFile()
{
    int iSrcLen=0,iTarLen=0;
    memcpy(&iSrcLen,pdu->caData,sizeof (int));
    memcpy(&iTarLen,pdu->caData+sizeof (int),sizeof (int));
    char *pSrcPath=new char[iSrcLen+1];
    char *pTarPath=new char[iTarLen+1];
    memset(pSrcPath,'\0',iSrcLen+1);
    memset(pTarPath,'\0',iTarLen+1);
    memcpy(pSrcPath,pdu->caMsg,iSrcLen);
    memcpy(pTarPath,pdu->caMsg+iSrcLen,iTarLen);
    bool ret=QFile::rename(pSrcPath,pTarPath);
    PDU *respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_MOVEFILE_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    delete [] pSrcPath;
    delete [] pTarPath;
    pSrcPath=NULL;
    pTarPath=NULL;
    return respdu;
}

PDU *MsgHandler::udloadFileInit()
{
    char caFileName[32]={'\0'};
    memcpy(caFileName,pdu->caData,32);
    m_iUploadTotalSize=0;
    m_iUploadReceivedSize=0;
    memcpy(&m_iUploadTotalSize,pdu->caData+32,sizeof (qint64));
    m_fUploadFile.setFileName(QString("%1/%2").arg(pdu->caMsg).arg(caFileName));
    bool ret=m_fUploadFile.open(QIODevice::WriteOnly);
    qDebug()<<"MsgHandler::udloadFileInit ret"<<ret;
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_UPLOAD_FILE_INIT_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    return respdu;
}

PDU *MsgHandler::udloadFileData()
{
    m_fUploadFile.write(pdu->caMsg,pdu->uiMsgLen);
    m_iUploadReceivedSize+=pdu->uiMsgLen;
    if(m_iUploadReceivedSize<m_iUploadTotalSize)
    {
        return NULL;
    }
    m_fUploadFile.close();
    bool ret=m_iUploadReceivedSize==m_iUploadTotalSize;
    qDebug()<<"MsgHandler::udloadFileData ret"<<ret;
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_UPLOAD_FILE_DATA_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    return respdu;
}

PDU *MsgHandler::shareFile()
{
    char strCurName[32]={'\0'};
    int iFriendNum=0;
    memcpy(&strCurName,pdu->caData,32);
    memcpy(&iFriendNum,pdu->caData+32,sizeof (int));
    int iSize=iFriendNum*32;
    PDU*resendpdu=mkPDU(pdu->uiMsgLen-iSize);
    resendpdu->uiType=pdu->uiType;
    memcpy(resendpdu->caData,&strCurName,32);
    memcpy(resendpdu->caMsg,pdu->caMsg+iSize,pdu->uiMsgLen-iSize);
    char caFriendName[32]={'\0'};
    for(int i=0;i<iFriendNum;i++)
    {
        memcpy(caFriendName,pdu->caMsg+32*i,32);
        MyTcpServer::getInstance().resend(caFriendName,resendpdu);
    }
    free(resendpdu);
    resendpdu=NULL;
    return NULL;
}

PDU *MsgHandler::shareFileAgree()
{
    QString strRecvPath=QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(pdu->caData);
    QString strSrcPath=QString(pdu->caMsg);
    int index=strSrcPath.lastIndexOf('/');
    QString strFileName=strSrcPath.right(strSrcPath.size()-index-1);
    strRecvPath=strRecvPath+"/"+strFileName;
    bool ret=QFile::copy(strSrcPath,strRecvPath);
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_SHAREFILE_AGREE_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    return respdu;
}
