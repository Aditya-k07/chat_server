#ifndef CLIENTHANDLER_H
#define CLIENTHANDLER_H

#include <QObject>
#include <QTcpSocket>
#include <QString>
#include "../common/message.h"

class ChatServer;
class User;
class Room;

class ClientHandler : public QObject
{
    Q_OBJECT

public:
    explicit ClientHandler(QTcpSocket* socket, ChatServer* server, QObject* parent = nullptr);
    ~ClientHandler();

    QTcpSocket* socket() const { return m_socket; }
    QString username() const { return m_username; }
    bool isAuthenticated() const { return m_authenticated; }

    void sendMessage(const Message& message);

    // Message handlers (called by ChatServer)
    void handleLogin(const Message& message);
    void handleCreateRoom(const Message& message);
    void handleJoinRoom(const Message& message);
    void handleLeaveRoom(const Message& message);
    void handleListRooms(const Message& message);
    void handleListUsers(const Message& message);
    void handleChatMessage(const Message& message);

signals:
    void disconnected(ClientHandler* handler);
    void messageReceived(const Message& message, ClientHandler* handler);

private slots:
    void onReadyRead();
    void onDisconnected();
    void onError(QAbstractSocket::SocketError error);

private:
    void sendError(const QString& errorMessage);

    QTcpSocket* m_socket;
    ChatServer* m_server;
    QString m_username;
    bool m_authenticated;
    QByteArray m_buffer;
};

#endif // CLIENTHANDLER_H
