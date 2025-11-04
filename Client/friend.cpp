#include "client.h"
#include "friend.h"
#include "protocol.h"
#include "ui_friend.h"
#include<QInputDialog>
#include <QMessageBox>
Friend::Friend(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Friend)
{
    ui->setupUi(this);
    m_pOnlineUser=new OnlineUser;
    m_pChat=new Chat;
}

Friend::~Friend()
{
    delete ui;
    delete m_pChat;
}

void Friend::flushFriend()
{
    QString strName=Client::getinstance().m_strLoginName;
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_FLUSH_FRIEND_REQUEST;
    memcpy(pdu->caData,strName.toStdString().c_str(),32);
    Client::getinstance().sendMsg(pdu);
}

void Friend::updateFriend_LW(QStringList userList)
{
    ui->listWidget->clear();
    ui->listWidget->addItems(userList);
}

QListWidget *Friend::getFriend_LW()
{
    return ui->listWidget;
}


void Friend::on_findUser_PB_clicked()
{
    QString strName=QInputDialog::getText(this,"搜索","用户名：");
    PDU*pdu=mkPDU();
    pdu->uiType= ENUM_TYPE_FIND_USER_REQUEST;
    memcpy(pdu->caData,strName.toStdString().c_str(),strName.toStdString().size());
    Client::getinstance().sendMsg(pdu);
}





void Friend::on_onlineUser_PB_clicked()
{
    if(m_pOnlineUser->isHidden())
    {
        m_pOnlineUser->show();
    }
    PDU *pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_ONLINE_USER_REQUEST;
    Client::getinstance().sendMsg(pdu);
}

void Friend::on_flush_PB_clicked()
{
    flushFriend();
}

void Friend::on_del_PB_clicked()
{
    QListWidgetItem*pItem=ui->listWidget->currentItem();
    if(!pItem)return;
    QString strTarName=pItem->text();
    int ret=QMessageBox::question(this,"提示",QString("是否确认删除好友%1?").arg(strTarName));
    if(ret!=QMessageBox::Yes)return;
    QString strCurName= Client::getinstance().m_strLoginName;
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_DEL_FRIEND_REQUEST;
    memcpy(pdu->caData,strCurName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strTarName.toStdString().c_str(),32);
    Client::getinstance().sendMsg(pdu);
}

void Friend::on_chat_PB_clicked()
{
    QListWidgetItem*pItem=ui->listWidget->currentItem();
    if(!pItem)return;
    if(m_pChat->isHidden())
    {
        m_pChat->show();
    }
    m_pChat->m_strChatName=pItem->text();
}
