#ifndef ROOM_H
#define ROOM_H

#include <QString>
#include <QStringList>
#include <QDateTime>
#include <QObject>

class Room : public QObject
{
    Q_OBJECT

public:
    explicit Room(const QString& name, const QString& description = "", QObject* parent = nullptr);
    ~Room() = default;

    QString name() const { return m_name; }
    QString description() const { return m_description; }
    QDateTime createdAt() const { return m_createdAt; }

    QStringList users() const { return m_users; }
    bool hasUser(const QString& username) const;
    void addUser(const QString& username);
    void removeUser(const QString& username);
    int userCount() const { return m_users.size(); }

signals:
    void userJoined(const QString& username);
    void userLeft(const QString& username);

private:
    QString m_name;
    QString m_description;
    QDateTime m_createdAt;
    QStringList m_users;
};

#endif // ROOM_H
