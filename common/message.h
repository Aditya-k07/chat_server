#ifndef MESSAGE_H
#define MESSAGE_H

#include <QString>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonValue>
#include <QByteArray>
#include <QStringList>
#include "protocol.h"

class Message
{
public:
    Message();
    Message(const QString& type);
    Message(const QJsonObject& json);

    QString type() const { return m_type; }
    void setType(const QString& type) { m_type = type; }

    QString username() const { return m_username; }
    void setUsername(const QString& username) { m_username = username; }

    QString password() const { return m_password; }
    void setPassword(const QString& password) { m_password = password; }

    QString roomName() const { return m_roomName; }
    void setRoomName(const QString& roomName) { m_roomName = roomName; }

    QString content() const { return m_content; }
    void setContent(const QString& content) { m_content = content; }

    QString status() const { return m_status; }
    void setStatus(const QString& status) { m_status = status; }

    QString errorMessage() const { return m_errorMessage; }
    void setErrorMessage(const QString& errorMessage) { m_errorMessage = errorMessage; }

    QString sessionToken() const { return m_sessionToken; }
    void setSessionToken(const QString& token) { m_sessionToken = token; }

    QStringList roomList() const { return m_roomList; }
    void setRoomList(const QStringList& rooms) { m_roomList = rooms; }

    QStringList userList() const { return m_userList; }
    void setUserList(const QStringList& users) { m_userList = users; }

    QString roomDescription() const { return m_roomDescription; }
    void setRoomDescription(const QString& desc) { m_roomDescription = desc; }

    // Convert to/from JSON
    QJsonObject toJson() const;
    static Message fromJson(const QByteArray& data);
    static Message fromJson(const QJsonObject& json);

    // Convert to byte array for sending
    QByteArray toByteArray() const;

private:
    QString m_type;
    QString m_username;
    QString m_password;
    QString m_roomName;
    QString m_content;
    QString m_status;
    QString m_errorMessage;
    QString m_sessionToken;
    QStringList m_roomList;
    QStringList m_userList;
    QString m_roomDescription;
};

#endif // MESSAGE_H
