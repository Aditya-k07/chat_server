#include "message.h"
#include <QJsonArray>
#include <QJsonValue>

Message::Message()
    : m_type("")
    , m_username("")
    , m_password("")
    , m_roomName("")
    , m_content("")
    , m_status("")
    , m_errorMessage("")
    , m_sessionToken("")
    , m_roomDescription("")
{
}

Message::Message(const QString& type)
    : m_type(type)
    , m_username("")
    , m_password("")
    , m_roomName("")
    , m_content("")
    , m_status("")
    , m_errorMessage("")
    , m_sessionToken("")
    , m_roomDescription("")
{
}

Message::Message(const QJsonObject& json)
{
    m_type = json["type"].toString();
    m_username = json["username"].toString();
    m_password = json["password"].toString();
    m_roomName = json["roomName"].toString();
    m_content = json["content"].toString();
    m_status = json["status"].toString();
    m_errorMessage = json["errorMessage"].toString();
    m_sessionToken = json["sessionToken"].toString();
    m_roomDescription = json["roomDescription"].toString();

    // Parse arrays
    if (json.contains("roomList")) {
        QJsonArray roomArray = json["roomList"].toArray();
        m_roomList.clear();
        for (const QJsonValue& value : roomArray) {
            m_roomList.append(value.toString());
        }
    }

    if (json.contains("userList")) {
        QJsonArray userArray = json["userList"].toArray();
        m_userList.clear();
        for (const QJsonValue& value : userArray) {
            m_userList.append(value.toString());
        }
    }
}

QJsonObject Message::toJson() const
{
    QJsonObject json;
    json["type"] = m_type;
    if (!m_username.isEmpty()) json["username"] = m_username;
    if (!m_password.isEmpty()) json["password"] = m_password;
    if (!m_roomName.isEmpty()) json["roomName"] = m_roomName;
    if (!m_content.isEmpty()) json["content"] = m_content;
    if (!m_status.isEmpty()) json["status"] = m_status;
    if (!m_errorMessage.isEmpty()) json["errorMessage"] = m_errorMessage;
    if (!m_sessionToken.isEmpty()) json["sessionToken"] = m_sessionToken;
    if (!m_roomDescription.isEmpty()) json["roomDescription"] = m_roomDescription;

    // Add arrays
    if (!m_roomList.isEmpty()) {
        QJsonArray roomArray;
        for (const QString& room : m_roomList) {
            roomArray.append(room);
        }
        json["roomList"] = roomArray;
    }

    if (!m_userList.isEmpty()) {
        QJsonArray userArray;
        for (const QString& user : m_userList) {
            userArray.append(user);
        }
        json["userList"] = userArray;
    }

    return json;
}

Message Message::fromJson(const QByteArray& data)
{
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        return Message();
    }
    return Message(doc.object());
}

Message Message::fromJson(const QJsonObject& json)
{
    return Message(json);
}

QByteArray Message::toByteArray() const
{
    QJsonDocument doc(toJson());
    QByteArray data = doc.toJson(QJsonDocument::Compact);
    data.append('\n'); // Add newline for message boundary
    return data;
}
