#include "clienthandler.h"
#include "chatserver.h"
#include "user.h"
#include "room.h"
#include "../common/protocol.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>
#include <QDebug>

ClientHandler::ClientHandler(QTcpSocket* socket, ChatServer* server, QObject* parent)
    : QObject(parent)
    , m_socket(socket)
    , m_server(server)
    , m_username("")
    , m_authenticated(false)
{
    connect(m_socket, &QTcpSocket::readyRead, this, &ClientHandler::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientHandler::onDisconnected);
    connect(m_socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
            this, &ClientHandler::onError);

    qDebug() << "New client connected from" << m_socket->peerAddress().toString();
}

ClientHandler::~ClientHandler()
{
    if (m_socket) {
        m_socket->deleteLater();
    }
}

void ClientHandler::sendMessage(const Message& message)
{
    if (m_socket && m_socket->state() == QAbstractSocket::ConnectedState) {
        QByteArray data = message.toByteArray();
        m_socket->write(data);
        m_socket->flush();
    }
}

void ClientHandler::onReadyRead()
{
    m_buffer.append(m_socket->readAll());

    // Process complete JSON messages (messages are separated by newlines or are complete JSON)
    while (m_buffer.contains('\n') || QJsonDocument::fromJson(m_buffer).isObject()) {
        int newlinePos = m_buffer.indexOf('\n');
        QByteArray messageData;

        if (newlinePos >= 0) {
            messageData = m_buffer.left(newlinePos);
            m_buffer = m_buffer.mid(newlinePos + 1);
        } else {
            // Try to parse as complete JSON
            QJsonDocument doc = QJsonDocument::fromJson(m_buffer);
            if (doc.isObject()) {
                messageData = m_buffer;
                m_buffer.clear();
            } else {
                // Incomplete message, wait for more data
                break;
            }
        }

        if (!messageData.isEmpty()) {
            Message message = Message::fromJson(messageData);
            if (!message.type().isEmpty()) {
                emit messageReceived(message, this);
            }
        }
    }
}

void ClientHandler::onDisconnected()
{
    qDebug() << "Client disconnected:" << m_username;
    emit disconnected(this);
}

void ClientHandler::onError(QAbstractSocket::SocketError error)
{
    qDebug() << "Socket error:" << error;
}

void ClientHandler::handleLogin(const Message& message)
{
    if (m_authenticated) {
        sendError("Already authenticated");
        return;
    }

    QString username = message.username();
    QString password = message.password();

    if (username.isEmpty() || password.isEmpty()) {
        sendError("Username and password required");
        return;
    }

    // Check if this is a registration or login
    User* user = m_server->getUser(username);
    if (!user) {
        // Register new user
        QString passwordHash = User::hashPassword(password);
        user = m_server->registerUser(username, passwordHash);
        if (!user) {
            sendError("Registration failed");
            return;
        }
    } else {
        // Login existing user
        QString passwordHash = User::hashPassword(password);
        if (user->passwordHash() != passwordHash) {
            sendError("Invalid credentials");
            return;
        }
    }

    // Generate session token
    QString token = QString("%1_%2").arg(username).arg(QDateTime::currentMSecsSinceEpoch());
    user->setSessionToken(token);
    user->setConnected(true);
    user->updateActivity();

    m_username = username;
    m_authenticated = true;

    Message response(Protocol::MSG_LOGIN_RESPONSE);
    response.setStatus(Protocol::STATUS_SUCCESS);
    response.setSessionToken(token);
    response.setUsername(username);
    sendMessage(response);

    qDebug() << "User authenticated:" << username;
}

void ClientHandler::handleCreateRoom(const Message& message)
{
    if (!m_authenticated) {
        sendError("Not authenticated");
        return;
    }

    QString roomName = message.roomName();
    if (roomName.isEmpty()) {
        sendError("Room name required");
        return;
    }

    Room* room = m_server->createRoom(roomName, message.roomDescription());
    if (!room) {
        sendError("Room already exists or creation failed");
        return;
    }

    Message response(Protocol::MSG_CREATE_ROOM);
    response.setStatus(Protocol::STATUS_SUCCESS);
    response.setRoomName(roomName);
    sendMessage(response);

    qDebug() << "Room created:" << roomName << "by" << m_username;
}

void ClientHandler::handleJoinRoom(const Message& message)
{
    if (!m_authenticated) {
        sendError("Not authenticated");
        return;
    }

    QString roomName = message.roomName();
    if (roomName.isEmpty()) {
        sendError("Room name required");
        return;
    }

    Room* room = m_server->getRoom(roomName);
    if (!room) {
        sendError("Room not found");
        return;
    }

    // Leave current room if in one
    User* user = m_server->getUser(m_username);
    if (user && !user->currentRoom().isEmpty()) {
        m_server->leaveRoom(m_username, user->currentRoom());
    }

    // Join new room
    if (m_server->joinRoom(m_username, roomName)) {
        Message response(Protocol::MSG_JOIN_ROOM);
        response.setStatus(Protocol::STATUS_SUCCESS);
        response.setRoomName(roomName);
        sendMessage(response);

        // Send user list
        Message userListMsg(Protocol::MSG_USER_LIST);
        userListMsg.setUserList(room->users());
        sendMessage(userListMsg);

        qDebug() << m_username << "joined room:" << roomName;
    } else {
        sendError("Failed to join room");
    }
}

void ClientHandler::handleLeaveRoom(const Message& message)
{
    if (!m_authenticated) {
        sendError("Not authenticated");
        return;
    }

    User* user = m_server->getUser(m_username);
    if (!user || user->currentRoom().isEmpty()) {
        sendError("Not in a room");
        return;
    }

    QString roomName = user->currentRoom();
    m_server->leaveRoom(m_username, roomName);

    Message response(Protocol::MSG_LEAVE_ROOM);
    response.setStatus(Protocol::STATUS_SUCCESS);
    sendMessage(response);

    qDebug() << m_username << "left room:" << roomName;
}

void ClientHandler::handleListRooms(const Message& message)
{
    if (!m_authenticated) {
        sendError("Not authenticated");
        return;
    }

    QStringList rooms = m_server->getRoomList();
    Message response(Protocol::MSG_ROOM_LIST);
    response.setRoomList(rooms);
    sendMessage(response);
}

void ClientHandler::handleListUsers(const Message& message)
{
    if (!m_authenticated) {
        sendError("Not authenticated");
        return;
    }

    User* user = m_server->getUser(m_username);
    if (!user || user->currentRoom().isEmpty()) {
        sendError("Not in a room");
        return;
    }

    Room* room = m_server->getRoom(user->currentRoom());
    if (!room) {
        sendError("Room not found");
        return;
    }

    Message response(Protocol::MSG_USER_LIST);
    response.setUserList(room->users());
    sendMessage(response);
}

void ClientHandler::handleChatMessage(const Message& message)
{
    if (!m_authenticated) {
        sendError("Not authenticated");
        return;
    }

    User* user = m_server->getUser(m_username);
    if (!user || user->currentRoom().isEmpty()) {
        sendError("Not in a room");
        return;
    }

    QString content = message.content();
    if (content.isEmpty()) {
        sendError("Message content required");
        return;
    }

    // Broadcast to room
    m_server->broadcastToRoom(user->currentRoom(), m_username, content);
}

void ClientHandler::sendError(const QString& errorMessage)
{
    Message error(Protocol::MSG_ERROR);
    error.setStatus(Protocol::STATUS_ERROR);
    error.setErrorMessage(errorMessage);
    sendMessage(error);
    qDebug() << "Error sent to" << m_username << ":" << errorMessage;
}
