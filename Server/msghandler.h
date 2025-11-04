#ifndef MSGHANDLER_H
#define MSGHANDLER_H


#include "protocol.h"
#include <QString>
#include"QFile"
class MsgHandler
{
public:
    MsgHandler();
    PDU *pdu;
    QFile m_fUploadFile;
    qint64 m_iUploadTotalSize;
    qint64 m_iUploadReceivedSize;
    PDU *regist();
    PDU *login(QString &m_strLoginName);
    PDU* findUser();
    PDU* onlineUser();
    PDU* addFriendInit();
    PDU* addFriendAgree();
    PDU* flushFriend();
    PDU* deleteFriend();
    PDU* chat();
    PDU* makeDir();
    PDU *flushFile();
    PDU *moveFile();
    PDU *udloadFileInit();
    PDU *udloadFileData();
    PDU *shareFile();
    PDU *shareFileAgree();
};

#endif // MSGHANDLER_H
