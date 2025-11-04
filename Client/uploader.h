#ifndef UPLOADER_H
#define UPLOADER_H

#include "protocol.h"

#include <QObject>

class Uploader : public QObject
{
    Q_OBJECT
public:
    explicit Uploader();
    Uploader(const QString strFilePath);
    QString m_strUploadSrcPath;
    void start();

public slots:
    void uploadFile();

signals:
    void errorMsgBox(const QString strErrorMsg);
    void uploadPDU(PDU*pdu);
    void finished();

};

#endif // UPLOADER_H
