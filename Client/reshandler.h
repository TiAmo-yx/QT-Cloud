#ifndef RESHANDLER_H
#define RESHANDLER_H

#include "protocol.h"



class ResHandler
{
public:
    ResHandler();
    PDU* pdu;
    void regist();
    void login();
    void findUser();
    void onlineUser();
    void addFriendInit();
    void addFriendResend();
    void addFriendAgree();
    void flushFriend();
    void deleteFriend();
    void chat();
    void makeDir();
    void flushFile();
    void moveFile();
    void updateFileInit();
    void updateFile();
    void shareFileResend();
    void shareFileAgree();
};

#endif // RESHANDLER_H
