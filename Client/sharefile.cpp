#include "sharefile.h"
#include "ui_sharefile.h"
#include"index.h"
#include "client.h"
ShareFile::ShareFile(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ShareFile)
{
    ui->setupUi(this);
}

ShareFile::~ShareFile()
{
    delete ui;
}

void ShareFile::updateFriend_LW()
{
    ui->listWidget->clear();
    QListWidget *friend_LW=Index::getInstance().getFriend()->getFriend_LW();
    for(int i=0;i<friend_LW->count();i++)
    {
        QListWidgetItem*friendItem=friend_LW->item(i);
        QListWidgetItem*newItem=new QListWidgetItem(*friendItem);
        ui->listWidget->addItem(newItem);
    }
}

void ShareFile::on_allSelect_PB_clicked()
{
    for(int i=0;i<ui->listWidget->count();i++)
    {
        ui->listWidget->item(i)->setSelected(true);
    }
}

void ShareFile::on_cancleSelect_PB_clicked()
{
    for(int i=0;i<ui->listWidget->count();i++)
    {
        ui->listWidget->item(i)->setSelected(false);
    }
}





void ShareFile::on_ok_PB_clicked()
{
    QString strShareFilePath=QString("%1/%2").arg(Index::getInstance().getFile()->strCurPath).arg(Index::getInstance().getFile()->m_strShareFileName);
    QList<QListWidgetItem*>pItems=ui->listWidget->selectedItems();
    PDU*pdu=mkPDU(pItems.size()*32+strShareFilePath.toStdString().size()+1);
    pdu->uiType=ENUM_TYPE_SHAREFILE_REQUEST;
    memcpy(pdu->caData,Client::getinstance().m_strLoginName.toStdString().c_str(),32);
    int iFriendNum=pItems.size();
    memcpy(pdu->caData+32,&iFriendNum,sizeof (int));
    for(int i=0;i<iFriendNum;i++)
    {
        memcpy(pdu->caMsg+32*i,pItems[i]->text().toStdString().c_str(),32);
    }
    memcpy(pdu->caMsg+32*iFriendNum,strShareFilePath.toStdString().c_str(),strShareFilePath.toStdString().size());
    Client::getinstance().sendMsg(pdu);
}
