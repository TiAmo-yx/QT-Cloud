#include "client.h"
#include "index.h"
#include "reshandler.h"
#include "string.h"
#include <QMessageBox>

ResHandler::ResHandler()
{

}

void ResHandler::regist()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        QMessageBox::information(&Client::getinstance(),"提示","注册成功！");
    }
    else
    {
        QMessageBox::information(&Client::getinstance(),"提示","注册失败！");
    }
}

void ResHandler::login()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        Client::getinstance().hide();
        Index::getInstance().show();
    }
    else
    {
        QMessageBox::information(&Client::getinstance(),"提示","登录失败！");
    }
}

void ResHandler::findUser()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    int ret;
    memcpy(&ret,pdu->caData+32,sizeof (int));
    qDebug()<<"findUser ret"<<ret;
    if(ret== -1)
    {
        QMessageBox::information(&Index::getInstance(),"提示",QString("%1 不存在").arg(caName));
    }
    else if(ret==0)
    {
        QMessageBox::information(&Index::getInstance(),"提示",QString("%1 离线").arg(caName));
    }
    else if(ret==1)
    {
        ret=QMessageBox::information(&Index::getInstance(),"提示",QString("%1 在线").arg(caName),"添加好友","取消");
        if(ret==0)
        {
            QString strCurName=Client::getinstance().m_strLoginName;
            QString strTatName=caName;
            PDU*pdu=mkPDU();
            pdu->uiType=ENUM_TYPE_ADD_FRIEND_INIT_REQUEST;
            memcpy(pdu->caData,strCurName.toStdString().c_str(),32);
            memcpy(pdu->caData+32,strTatName.toStdString().c_str(),32);
            Client::getinstance().sendMsg(pdu);
        }
    }
}

void ResHandler::onlineUser()
{
    char caTmp[32]={'\0'};
    uint usernum=pdu->uiMsgLen/32;
    QStringList userList;
    for(uint i=0;i<usernum;i++)
    {
        memcpy(caTmp,pdu->caMsg+32*i,32);
        userList.append(caTmp);
    }
    Index::getInstance().getFriend()->m_pOnlineUser->updateOnlineUser(userList);
}

void ResHandler::addFriendInit()
{
    int ret;
    memcpy(&ret,pdu->caData,sizeof (int));
    qDebug()<<"addFriendInit ret"<<ret;
    if(ret== -1)
    {
        QMessageBox::information(&Index::getInstance(),"提示","添加失败，内部错误！");
    }
    else if(ret==0)
    {
        QMessageBox::information(&Index::getInstance(),"提示","该用户离线");
    }
    else if(ret==-2)
    {
        QMessageBox::information(&Index::getInstance(),"提示","该用户已经是好友");
    }
}

void ResHandler::addFriendResend()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    int ret=QMessageBox::question(&Index::getInstance(),"提示",QString("是否同意用户 %1 的添加好友请求").arg(caName));
    if(ret!=QMessageBox::Yes)
    {
        return;
    }
    PDU *respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_ADD_FRIEND_AGREE_REQUEST;
    memcpy(respdu->caData,pdu->caData,64);
    Client::getinstance().sendMsg(respdu);
}

void ResHandler::addFriendAgree()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        QMessageBox::information(&Index::getInstance(),"提示","添加好友成功！");
        Index::getInstance().getFriend()->flushFriend();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","添加好友失败！");
    }
}

void ResHandler::flushFriend()
{
    QStringList userList;
    char caTmp[32]={'\0'};
    int len=pdu->uiMsgLen/32;
    for(int i=0;i<len;i++)
    {
        memcpy(caTmp,pdu->caMsg+i*32,32);
        userList.append(caTmp);
    }
    Index::getInstance().getFriend()->updateFriend_LW(userList);
}

void ResHandler::deleteFriend()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        Index::getInstance().getFriend()->flushFriend();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","删除好友失败！");
    }
}

void ResHandler::chat()
{
    char caChatName[32]={'\0'};
    memcpy(caChatName,pdu->caData,32);
    Chat*c=Index::getInstance().getFriend()->m_pChat;
    if(c->isHidden())
    {
        c->show();
    }
    c->updateShow_TE(QString("%1:%2").arg(caChatName).arg(pdu->caMsg));
    c->m_strChatName=caChatName;
}

void ResHandler::makeDir()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        Index::getInstance().getFile()->flushfile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","添加文件夹失败！");
    }

}

void ResHandler::flushFile()
{
    int iCount=pdu->uiMsgLen/sizeof (FileInfo);
    QList<FileInfo*>pFileList;
    for(int i=0;i<iCount;i++)
    {
        FileInfo*pFileInfo=new FileInfo;
        memcpy(pFileInfo,pdu->caMsg+i*sizeof (FileInfo),sizeof (FileInfo));
        pFileList.append(pFileInfo);
    }
    Index::getInstance().getFile()->updateFile_LW(pFileList);
}

void ResHandler::moveFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        Index::getInstance().getFile()->flushfile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","移动文件失败！");
    }

}

void ResHandler::updateFileInit()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        Index::getInstance().getFile()->uploadFile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","创建文件失败！");
    }
}

void ResHandler::updateFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        Index::getInstance().getFile()->flushfile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","上传文件失败！");
    }
}

void ResHandler::shareFileResend()
{
    QString strShareFilePath=QString(pdu->caMsg);
    int index=strShareFilePath.lastIndexOf('/');
    QString strFileName=strShareFilePath.right(strShareFilePath.size()-index-1);
    int ret=QMessageBox::question(&Index::getInstance(),"分享文件",QString("%1 分享文件：%2\n是否接收？").arg(pdu->caData).arg(strFileName));
    if(ret!=QMessageBox::Yes)
    {
        return;
    }
    PDU*respdu=mkPDU(pdu->uiMsgLen);
    respdu->uiType=ENUM_TYPE_SHAREFILE_AGREE_REQUEST;
    memcpy(respdu->caData,Client::getinstance().m_strLoginName.toStdString().c_str(),32);
    memcpy(respdu->caMsg,pdu->caMsg,pdu->uiMsgLen);
    Client::getinstance().sendMsg(respdu);
}

void ResHandler::shareFileAgree()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        Index::getInstance().getFile()->flushfile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","接收分享文件失败！");
    }
}
