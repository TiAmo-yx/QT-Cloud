#include "chat.h"
#include "client.h"
#include "ui_chat.h"
Chat::Chat(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Chat)
{
    ui->setupUi(this);
}

Chat::~Chat()
{
    delete ui;
}

void Chat::updateShow_TE(QString strMsg)
{
    ui->show_TE->append(strMsg);
}

void Chat::on_send_PB_clicked()
{
    QString strSendMsg=ui->input_LE->text();
    if(strSendMsg.isEmpty())return;
    ui->input_LE->clear();
    this->updateShow_TE(QString("我:%1").arg(strSendMsg));
    QString caCurName=Client::getinstance().m_strLoginName;
    PDU*pdu=mkPDU(strSendMsg.toStdString().size());
    pdu->uiType=ENUM_TYPE_CHAT_REQUEST;
    memcpy(pdu->caData,caCurName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,m_strChatName.toStdString().c_str(),32);
    memcpy(pdu->caMsg,strSendMsg.toStdString().c_str(),strSendMsg.toStdString().size());
    Client::getinstance().sendMsg(pdu);
}
