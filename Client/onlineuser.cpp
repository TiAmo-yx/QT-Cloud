#include "onlineuser.h"
#include "ui_onlineuser.h"
#include"client.h"
#include "string.h"
OnlineUser::OnlineUser(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::OnlineUser)
{
    ui->setupUi(this);
}

OnlineUser::~OnlineUser()
{
    delete ui;
}

void OnlineUser::updateOnlineUser(QStringList strList)
{
    ui->listWidget->clear();
    ui->listWidget->addItems(strList);
}

void OnlineUser::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString strCurName=Client::getinstance().m_strLoginName;
    QString strTarName=item->text();
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_ADD_FRIEND_INIT_REQUEST;
    memcpy(pdu->caData,strCurName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strTarName.toStdString().c_str(),32);
    Client::getinstance().sendMsg(pdu);
}
