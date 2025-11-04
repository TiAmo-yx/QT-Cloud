#include "uploader.h"

#include <QFile>
#include <QThread>

Uploader::Uploader()
{

}

Uploader::Uploader(const QString strFilePath):m_strUploadSrcPath(strFilePath)
{

}

void Uploader::start()
{
    QThread* thread=new QThread;
    this->moveToThread(thread);
    connect(thread,&QThread::started,this,&Uploader::uploadFile);
    connect(this,&Uploader::finished,thread,&QThread::quit);
    connect(thread,&QThread::finished,thread,&QThread::deleteLater);
    thread->start();
}

void Uploader::uploadFile()
{
    QFile file(m_strUploadSrcPath);
    if(!file.open(QIODevice::ReadOnly))
    {
        emit errorMsgBox("打开文件失败");
        emit finished();
        return;
    }
    while(1)
    {
        PDU*pdu=mkPDU(4096);
        pdu->uiType=ENUM_TYPE_UPLOAD_FILE_DATA_REQUEST;
        qint64 ret=file.read(pdu->caMsg,4096);
        if(ret==0)
        {
            break;
        }
        if(ret<0)
        {
            emit errorMsgBox("读取文件失败");
            emit finished();
            return;
        }
        pdu->uiMsgLen=ret;
        pdu->uiTotalLen=ret+sizeof (PDU);
        emit uploadPDU(pdu);
    }
    emit finished();
}
