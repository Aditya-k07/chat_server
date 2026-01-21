#include "room.h"

Room::Room(const QString& name, const QString& description, QObject* parent)
    : QObject(parent)
    , m_name(name)
    , m_description(description)
    , m_createdAt(QDateTime::currentDateTime())
{
}

bool Room::hasUser(const QString& username) const
{
    return m_users.contains(username);
}

void Room::addUser(const QString& username)
{
    if (!m_users.contains(username)) {
        m_users.append(username);
        emit userJoined(username);
    }
}

void Room::removeUser(const QString& username)
{
    if (m_users.removeAll(username) > 0) {
        emit userLeft(username);
    }
}
