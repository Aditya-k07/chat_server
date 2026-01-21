#include "user.h"
#include <QCryptographicHash>
#include <QDateTime>

User::User(const QString& username, const QString& passwordHash, QObject* parent)
    : QObject(parent)
    , m_username(username)
    , m_passwordHash(passwordHash)
    , m_sessionToken("")
    , m_currentRoom("")
    , m_connected(false)
    , m_lastActivity(QDateTime::currentDateTime())
{
}

QString User::hashPassword(const QString& password)
{
    QCryptographicHash hash(QCryptographicHash::Sha256);
    hash.addData(password.toUtf8());
    return hash.result().toHex();
}
