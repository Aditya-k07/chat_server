#ifndef USER_H
#define USER_H

#include <QString>
#include <QDateTime>
#include <QObject>

class User : public QObject
{
    Q_OBJECT

public:
    explicit User(const QString& username, const QString& passwordHash, QObject* parent = nullptr);
    ~User() = default;

    QString username() const { return m_username; }
    QString passwordHash() const { return m_passwordHash; }
    QString sessionToken() const { return m_sessionToken; }
    void setSessionToken(const QString& token) { m_sessionToken = token; }

    QString currentRoom() const { return m_currentRoom; }
    void setCurrentRoom(const QString& room) { m_currentRoom = room; }

    bool isAuthenticated() const { return !m_sessionToken.isEmpty(); }
    bool isConnected() const { return m_connected; }
    void setConnected(bool connected) { m_connected = connected; }

    QDateTime lastActivity() const { return m_lastActivity; }
    void updateActivity() { m_lastActivity = QDateTime::currentDateTime(); }

    static QString hashPassword(const QString& password);

private:
    QString m_username;
    QString m_passwordHash;
    QString m_sessionToken;
    QString m_currentRoom;
    bool m_connected;
    QDateTime m_lastActivity;
};

#endif // USER_H
