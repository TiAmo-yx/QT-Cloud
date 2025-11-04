#include "operatedb.h"
#include<QDebug>
#include<QSqlError>
#include <QSqlQuery>
OperateDb &OperateDb::getInstance()
{
    static OperateDb instance;
    return instance;
}

void OperateDb::connect()
{
    m_db.setHostName("localhost");
    m_db.setPort(3306);
    m_db.setUserName("root");
    m_db.setPassword("");
    m_db.setDatabaseName("mydb");
    if(m_db.open())
    {
        qDebug()<<"连接数据库成功！";
    }
    else
    {
        qDebug()<<"连接数据库失败！"<<m_db.lastError().text();
    }
}

OperateDb::~OperateDb()
{
    m_db.close();
}

bool OperateDb::handleRegist(const char *caName, const char *caPwd)
{
    if(caName==NULL||caPwd==NULL)
    {
        return false;
    }
    QString sql=QString("select * from user_info where name='%1'").arg(caName);
    qDebug()<<"查询用户是否存在 sql"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)||q.next())
    {
        return false;
    }
    sql=QString("insert into user_info(name,pwd) values ('%1','%2')").arg(caName).arg(caPwd);
     qDebug()<<"添加新用户 sql"<<sql;

     return  q.exec(sql);
}

bool OperateDb::handleLogin(const char *caName, const char *caPwd)
{
    if(caName==NULL||caPwd==NULL)
    {
        return  false;
    }
    QString sql=QString("select * from user_info where name='%1'and pwd='%2'").arg(caName).arg(caPwd);
    qDebug()<<"查询用户是否存在 sql"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)||!q.next())
    {
        return false;
    }
    sql=QString("update user_info set online=1 where name='%1'").arg(caName);
    return q.exec(sql);
}

void OperateDb::handleOffline(const char *caName)
{
    if(caName==NULL)
    {
        return;
    }
    QString sql=QString("update user_info set online=0 where name='%1'").arg(caName);
    QSqlQuery q;
    q.exec(sql);
}

int OperateDb::handleFindUser(const char *caName)
{
    if(caName==NULL)
    {
        return -2;
    }
    QString sql=QString("select online from user_info where name='%1'").arg(caName);
    QSqlQuery q;
    q.exec(sql);
    if(q.next())
    {
        return q.value(0).toInt();
    }
    return -1;
}

QStringList OperateDb::handleOnlineUser()
{
    QString sql=QString("select name from user_info where online=1");
    qDebug()<<"在线用户 sql"<<sql;
    QSqlQuery q;
    q.exec(sql);
    QStringList result;
    while(q.next())
    {
        result.append(q.value(0).toString());
    }
    return result;
}

int OperateDb::handleAddFriend(const char*caCurName,const char*caTarName)
{
    if(caCurName==NULL||caTarName==NULL)return -1;
    QString sql=QString(R"(select * from friend where
                        (
                            user_id=(select id from user_info where name='%1')
                            and
                            friend_id=(select id from user_info where name='%2')
                        )
                        or
                        (
                            user_id=(select id from user_info where name='%2')
                            and
                            friend_id=(select id from user_info where name='%1')
                        ))").arg(caCurName).arg(caTarName);
    qDebug()<<"handleAddFriend sql"<<sql;
    QSqlQuery q;
    q.exec(sql);
    if(q.next())return -2;
    sql=QString("select online from user_info where name='%1'").arg(caTarName);
    qDebug()<<"在线用户 sql"<<sql;
    q.exec(sql);
    if(q.next())
    {
        return q.value(0).toInt();
    }
    return -1;
}

bool OperateDb::handleAddFriendAgree(const char *caCurName, const char *caTarName)
{
    if(caCurName==NULL||caTarName==NULL)return false;
    QString sql=QString(R"(
                        insert into friend(user_id,friend_id)
                        select u1.id,u2.id from user_info u1 ,user_info u2 where u1.name='%1' and u2.name='%2')").arg(caCurName).arg(caTarName);
    qDebug()<<"handleAddFriendAgree sql"<<sql;
    QSqlQuery q;
    return q.exec(sql);
}

QStringList OperateDb::handleFlushUser(const char *caName)
{

    QString sql=QString(R"(
                        select name from user_info where online=1 and id in (

                          select friend_id from friend where user_id=(select id from user_info where name='%1')
                          union
                          select user_id from friend where friend_id=(select id from user_info where name='%1')
                        )
                        )").arg(caName);
    qDebug()<<"handleFlushUser sql"<<sql;
    QSqlQuery q;
    q.exec(sql);
    QStringList result;
    while(q.next())
    {
        result.append(q.value(0).toString());
    }
    return result;
}

bool OperateDb::handleDeleteFriend(const char *caCurName, const char *caTarName)
{
    if(caCurName==NULL||caTarName==NULL)return false;
    QString sql=QString(R"(select * from friend where
                        (
                            user_id=(select id from user_info where name='%1')
                            and
                            friend_id=(select id from user_info where name='%2')
                        )
                        or
                        (
                            user_id=(select id from user_info where name='%2')
                            and
                            friend_id=(select id from user_info where name='%1')
                        ))").arg(caCurName).arg(caTarName);
    qDebug()<<"handleDeleteFriend 判断是否是好友 sql"<<sql;
    QSqlQuery q;
    q.exec(sql);
    if(!q.next())return false;
    sql=QString(R"(delete from friend where
                (
                    user_id=(select id from user_info where name='%1')
                    and
                    friend_id=(select id from user_info where name='%2')
                )
                or
                (
                    user_id=(select id from user_info where name='%2')
                    and
                    friend_id=(select id from user_info where name='%1')
                ))").arg(caCurName).arg(caTarName);
    qDebug()<<"删除用户 sql"<<sql;
    return q.exec(sql);
}

OperateDb::OperateDb(QObject *parent) : QObject(parent)
{
    m_db = QSqlDatabase::addDatabase("QMYSQL");
}
