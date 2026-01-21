#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QMap>
#include <QString>
#include <QStringList>
#include "../common/message.h"

class ClientHandler;
class User;
class Room;

class ChatServer : public QObject
{
    Q_OBJECT

public:
    explicit ChatServer(QObject* parent = nullptr);
    ~ChatServer();

    bool start(quint16 port = 5000);
    void stop();
    bool isRunning() const { return m_server && m_server->isListening(); }

    // User management
    User* getUser(const QString& username);
    User* registerUser(const QString& username, const QString& passwordHash);
    QStringList getConnectedUsers() const;

    // Room management
    Room* getRoom(const QString& roomName);
    Room* createRoom(const QString& roomName, const QString& description = "");
    bool joinRoom(const QString& username, const QString& roomName);
    bool leaveRoom(const QString& username, const QString& roomName);
    QStringList getRoomList() const;

    // Messaging
    void broadcastToRoom(const QString& roomName, const QString& sender, const QString& message);

    // Statistics
    int clientCount() const { return m_clients.size(); }
    int roomCount() const { return m_rooms.size(); }
    int userCount() const { return m_users.size(); }

signals:
    void clientConnected(const QString& address);
    void clientDisconnected(const QString& username);
    void roomCreated(const QString& roomName);
    void messageReceived(const QString& from, const QString& to, const QString& message);

private slots:
    void onNewConnection();
    void onClientDisconnected(ClientHandler* handler);
    void onMessageReceived(const Message& message, ClientHandler* handler);

private:
    QTcpServer* m_server;
    QMap<QTcpSocket*, ClientHandler*> m_clients;
    QMap<QString, User*> m_users;
    QMap<QString, Room*> m_rooms;
    QString generateSessionToken(const QString& username);
};

#endif // CHATSERVER_H
