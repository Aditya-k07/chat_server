#ifndef CHATCLIENT_H
#define CHATCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QString>
#include <QStringList>
#include "../common/message.h"

class ChatClient : public QObject
{
    Q_OBJECT

public:
    explicit ChatClient(QObject* parent = nullptr);
    ~ChatClient();

    bool connectToServer(const QString& host, quint16 port);
    void disconnectFromServer();
    bool isConnected() const { return m_socket && m_socket->state() == QAbstractSocket::ConnectedState; }

    // Authentication
    void login(const QString& username, const QString& password);
    bool isAuthenticated() const { return m_authenticated; }
    QString username() const { return m_username; }
    QString sessionToken() const { return m_sessionToken; }

    // Room operations
    void createRoom(const QString& roomName, const QString& description = "");
    void joinRoom(const QString& roomName);
    void leaveRoom();
    void listRooms();
    void listUsers();

    // Messaging
    void sendMessage(const QString& message);

signals:
    void connected();
    void disconnected();
    void connectionError(const QString& error);
    void loginSuccess(const QString& username, const QString& token);
    void loginFailed(const QString& error);
    void roomCreated(const QString& roomName);
    void roomJoined(const QString& roomName);
    void roomLeft();
    void roomListReceived(const QStringList& rooms);
    void userListReceived(const QStringList& users);
    void userJoined(const QString& username);
    void userLeft(const QString& username);
    void messageReceived(const QString& sender, const QString& message);
    void errorReceived(const QString& error);

private slots:
    void onConnected();
    void onDisconnected();
    void onError(QAbstractSocket::SocketError error);
    void onReadyRead();

private:
    void sendMessage(const Message& message);
    void handleMessage(const Message& message);

    QTcpSocket* m_socket;
    QString m_username;
    QString m_sessionToken;
    bool m_authenticated;
    QString m_currentRoom;
    QByteArray m_buffer;
};

#endif // CHATCLIENT_H
