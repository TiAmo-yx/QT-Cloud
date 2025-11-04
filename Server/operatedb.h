#ifndef OPERATEDB_H
#define OPERATEDB_H

#include "protocol.h"

#include <QObject>
#include<QSqlDatabase>
class OperateDb : public QObject
{
    Q_OBJECT
public:
    static OperateDb&getInstance();
    void connect();
    ~OperateDb();
    bool handleRegist(const char*caName,const char* caPwd);
    bool handleLogin(const char*caName,const char* caPwd);
    void handleOffline(const char *caName);
    int handleFindUser(const char *caName);
    QStringList handleOnlineUser();
    int handleAddFriend(const char*caCurName,const char*caTarName);
    bool handleAddFriendAgree(const char*caCurName,const char*caTarName);
    QStringList handleFlushUser(const char *caName);
    bool handleDeleteFriend(const char*caCurName,const char*caTarName);
private:
    explicit OperateDb(QObject *parent = nullptr);
    OperateDb(const OperateDb &n)=delete;
    OperateDb&operator=(const OperateDb&)=delete ;
    QSqlDatabase m_db;

signals:

};

#endif // OPERATEDB_H
