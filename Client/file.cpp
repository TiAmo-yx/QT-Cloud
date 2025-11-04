#include "client.h"
#include "file.h"
#include "ui_file.h"
#include"QMessageBox"
#include "uploader.h"
#include "index.h"
#include <QFileDialog>
#include <QInputDialog>

File::File(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::File)
{
    ui->setupUi(this);
    strUserPath=QString("%1/%2").arg(Client::getinstance().m_strRootPath).arg(Client::getinstance().m_strLoginName);
    strCurPath=strUserPath;
    m_pShareFile=new ShareFile;
}

File::~File()
{
    delete ui;
    delete m_pShareFile;
}

void File::flushfile()
{
    PDU*pdu=mkPDU(strCurPath.toStdString().size()+1);
    pdu->uiType=ENUM_TYPE_FLUSHFILE_REQUEST;
    memcpy(pdu->caMsg,strCurPath.toStdString().c_str(),strCurPath.toStdString().size());
    Client::getinstance().sendMsg(pdu);
}

void File::uploadFile()
{
   Uploader*uploader=new Uploader(m_strUploadSrcPath);
   connect(uploader,&Uploader::errorMsgBox,this,&File::errorBox);
   connect(uploader,&Uploader::uploadPDU,&Client::getinstance(),&Client::sendMsg);
   uploader->start();
}

void File::updateFile_LW(QList<FileInfo*>pFileList)
{
    foreach(FileInfo* pFileInfo,m_pFileList)
    {
        delete pFileInfo;
    }
    m_pFileList.clear();
    m_pFileList=pFileList;
    ui->listWidget->clear();
    foreach(FileInfo* pFileInfo,pFileList)
    {
        QListWidgetItem* pItem=new QListWidgetItem;
        if(pFileInfo->iType==0)
        {
            pItem->setIcon(QIcon(QPixmap(":/dir.png")));
        }
        else if(pFileInfo->iType==1)
        {
            pItem->setIcon(QIcon(QPixmap(":/file.png")));
        }
        pItem->setText(pFileInfo->caName);
        ui->listWidget->addItem(pItem);
    }
}

void File::on_mkdir_PB_clicked()
{
    QString strPath=strCurPath;
    QString strDirName=QInputDialog::getText(this,"创建文件夹","文件名：");
    qDebug()<<"on_mkdir_PB_clicked strCurPath"<<strPath;
    if(strDirName.isEmpty()||strDirName.toStdString().size()>32)
    {
        QMessageBox::information(this,"提示","文件夹名为空或不合法");
        return;
    }
    uint size=strPath.toStdString().size()+1;
    PDU*pdu=mkPDU(size);
    pdu->uiType=ENUM_TYPE_MAKE_DIR_REQUEST;
    memcpy(pdu->caMsg,strPath.toStdString().c_str(),strPath.toStdString().size());
    qDebug()<<"on_mkdir_PB_clicked pdu->caMsg"<<pdu->caMsg;
    memcpy(pdu->caData,strDirName.toStdString().c_str(),32);
    Client::getinstance().sendMsg(pdu);
}

void File::on_flush_PB_clicked()
{
    flushfile();
}

void File::on_listWidget_itemDoubleClicked(QListWidgetItem *item)

{
    foreach(FileInfo* pFileInfo, m_pFileList)
    {
        if(pFileInfo->caName==item->text()&&pFileInfo->iType!=0)
        {
            return;
        }

    }
    strCurPath=QString("%1/%2").arg(strCurPath).arg(item->text());
    flushfile();
}

void File::on_return_PB_clicked()
{
    if(strUserPath==strCurPath)return;
    int index=strCurPath.lastIndexOf('/');
    strCurPath.remove(index,strCurPath.size()-index);
    flushfile();
}

void File::on_mv_PB_clicked()
{
    if(ui->mv_PB->text()=="移动文件")
    {
        QListWidgetItem *pItem=ui->listWidget->currentItem();
        if(pItem==NULL)
        {
            QMessageBox::information(this,"移动文件","请选择要移动的文件");
            return;
        }
        QMessageBox::information(this,"移动文件","请选择要移动到的目录");
        ui->mv_PB->setText("确认/取消");
        m_strMvSrcPath=strCurPath;
        m_strMvName=pItem->text();
        return;
    }
    QListWidgetItem *pItem=ui->listWidget->currentItem();
    QString strTarPath;
    if(pItem==NULL)
    {
        strTarPath=strCurPath+"/"+m_strMvName;
    }
    else
    {
        foreach(FileInfo*pFileInfo,m_pFileList)
        {
            if(pFileInfo->caName==pItem->text()&&pFileInfo->iType!=0)
            {
                 QMessageBox::information(this,"移动文件","选择的不是文件夹，无法移动");
                 return;
            }
        }
        strTarPath=QString("%1/%2/%3").arg(strCurPath).arg(pItem->text()).arg(m_strMvName);
    }
    ui->mv_PB->setText("移动文件");
    int ret=QMessageBox::information(this,"移动文件","是否确认移动到选择的路径下","确定","取消");
    if(ret!=0)return;
    QString strSrcPath=QString("%1/%2").arg(m_strMvSrcPath).arg(m_strMvName);
    int iSrcLen=strSrcPath.toStdString().size();
    int iTarLen=strTarPath.toStdString().size();
    PDU*pdu=mkPDU(iSrcLen+iTarLen+1);
    pdu->uiType=ENUM_TYPE_MOVEFILE_REQUEST;
    memcpy(pdu->caMsg,strSrcPath.toStdString().c_str(),iSrcLen);
    memcpy(pdu->caMsg+iSrcLen,strTarPath.toStdString().c_str(),iTarLen);
    memcpy(pdu->caData,&iSrcLen,sizeof (int));
    memcpy(pdu->caData+sizeof (int),&iTarLen,sizeof (int));
    Client::getinstance().sendMsg(pdu);
}

void File::on_upload_PB_clicked()
{
    m_strUploadSrcPath.clear();
    m_strUploadSrcPath=QFileDialog::getOpenFileName();
    qDebug()<<"on_upload_PB_clicked  m_strUploadSrcPath"<<m_strUploadSrcPath;
    QString strFileName=m_strUploadSrcPath.right(m_strUploadSrcPath.size()-m_strUploadSrcPath.lastIndexOf('/')-1);
    qDebug()<<"on_upload_PB_clicked  strFileName"<<strFileName;
    QFile file(m_strUploadSrcPath);
    qint64 iFileSize=file.size();
    PDU *pdu=mkPDU(strCurPath.toStdString().size());
    pdu->uiType=ENUM_TYPE_UPLOAD_FILE_INIT_REQUEST;
    memcpy(pdu->caData,strFileName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,&iFileSize,sizeof (qint64));
    memcpy(pdu->caMsg,strCurPath.toStdString().c_str(),strCurPath.toStdString().size());
    Client::getinstance().sendMsg(pdu);
}

void File::errorBox(const QString strErrorMsg)
{
     QMessageBox::information(&Index::getInstance(),"提示",strErrorMsg);
}




void File::on_share_PB_clicked()
{
    QListWidgetItem *pItem=ui->listWidget->currentItem();
    if(pItem==NULL)
    {
        QMessageBox::information(this,"分享文件","请选择要分享的文件");
        return;
    }
    m_pShareFile->updateFriend_LW();
    m_strShareFileName=pItem->text();
    if(m_pShareFile->isHidden())
    {
        m_pShareFile->show();
    }
}
