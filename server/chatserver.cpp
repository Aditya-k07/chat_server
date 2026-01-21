#include "chatserver.h"
#include "clienthandler.h"
#include "user.h"
#include "room.h"
#include "../common/protocol.h"
#include <QTcpSocket>
#include <QHostAddress>
#include <QDebug>
#include <QDateTime>

ChatServer::ChatServer(QObject* parent)
    : QObject(parent)
    , m_server(nullptr)
{
    m_server = new QTcpServer(this);
    connect(m_server, &QTcpServer::newConnection, this, &ChatServer::onNewConnection);
}

ChatServer::~ChatServer()
{
    stop();
    qDeleteAll(m_users);
    qDeleteAll(m_rooms);
}

bool ChatServer::start(quint16 port)
{
    if (m_server->isListening()) {
        qDebug() << "Server already running";
        return true;
    }

    if (!m_server->listen(QHostAddress::Any, port)) {
        qDebug() << "Failed to start server:" << m_server->errorString();
        return false;
    }

    qDebug() << "Chat server started on port" << port;
    return true;
}

void ChatServer::stop()
{
    if (m_server && m_server->isListening()) {
        m_server->close();
        qDebug() << "Server stopped";
    }

    // Disconnect all clients
    for (ClientHandler* handler : m_clients.values()) {
        handler->socket()->disconnectFromHost();
    }
    m_clients.clear();
}

void ChatServer::onNewConnection()
{
    QTcpSocket* socket = m_server->nextPendingConnection();
    if (!socket) {
        return;
    }

    ClientHandler* handler = new ClientHandler(socket, this, this);
    m_clients[socket] = handler;

    connect(handler, &ClientHandler::disconnected, this, &ChatServer::onClientDisconnected);
    connect(handler, &ClientHandler::messageReceived, this, &ChatServer::onMessageReceived);

    emit clientConnected(socket->peerAddress().toString());
    qDebug() << "New client connected. Total clients:" << m_clients.size();
}

void ChatServer::onClientDisconnected(ClientHandler* handler)
{
    QString username = handler->username();
    
    // Leave room if in one
    if (!username.isEmpty()) {
        User* user = getUser(username);
        if (user && !user->currentRoom().isEmpty()) {
            leaveRoom(username, user->currentRoom());
        }
        if (user) {
            user->setConnected(false);
        }
    }

    QTcpSocket* socket = handler->socket();
    m_clients.remove(socket);
    handler->deleteLater();

    emit clientDisconnected(username);
    qDebug() << "Client disconnected:" << username << "Total clients:" << m_clients.size();
}

void ChatServer::onMessageReceived(const Message& message, ClientHandler* handler)
{
    QString type = message.type();

    if (type == Protocol::MSG_LOGIN) {
        handler->handleLogin(message);
    } else if (type == Protocol::MSG_CREATE_ROOM) {
        handler->handleCreateRoom(message);
    } else if (type == Protocol::MSG_JOIN_ROOM) {
        handler->handleJoinRoom(message);
    } else if (type == Protocol::MSG_LEAVE_ROOM) {
        handler->handleLeaveRoom(message);
    } else if (type == Protocol::MSG_LIST_ROOMS) {
        handler->handleListRooms(message);
    } else if (type == Protocol::MSG_LIST_USERS) {
        handler->handleListUsers(message);
    } else if (type == Protocol::MSG_CHAT_MESSAGE) {
        handler->handleChatMessage(message);
    } else {
        qDebug() << "Unknown message type:" << type;
    }
}

User* ChatServer::getUser(const QString& username)
{
    return m_users.value(username, nullptr);
}

User* ChatServer::registerUser(const QString& username, const QString& passwordHash)
{
    if (m_users.contains(username)) {
        return nullptr; // User already exists
    }

    User* user = new User(username, passwordHash, this);
    m_users[username] = user;
    qDebug() << "User registered:" << username;
    return user;
}

QStringList ChatServer::getConnectedUsers() const
{
    QStringList users;
    for (User* user : m_users.values()) {
        if (user->isConnected()) {
            users.append(user->username());
        }
    }
    return users;
}

Room* ChatServer::getRoom(const QString& roomName)
{
    return m_rooms.value(roomName, nullptr);
}

Room* ChatServer::createRoom(const QString& roomName, const QString& description)
{
    if (m_rooms.contains(roomName)) {
        return nullptr; // Room already exists
    }

    Room* room = new Room(roomName, description, this);
    m_rooms[roomName] = room;
    
    connect(room, &Room::userJoined, this, [this, roomName](const QString& username) {
        // Notify all clients in room
        Room* room = getRoom(roomName);
        if (room) {
            for (const QString& user : room->users()) {
                User* u = getUser(user);
                if (u && u->isConnected()) {
                    // Find client handler for this user
                    for (ClientHandler* handler : m_clients.values()) {
                        if (handler->username() == user) {
                            Message msg(Protocol::MSG_USER_JOINED);
                            msg.setUsername(username);
                            msg.setRoomName(roomName);
                            handler->sendMessage(msg);
                            break;
                        }
                    }
                }
            }
        }
    });

    connect(room, &Room::userLeft, this, [this, roomName](const QString& username) {
        // Notify all clients in room
        Room* room = getRoom(roomName);
        if (room) {
            for (const QString& user : room->users()) {
                User* u = getUser(user);
                if (u && u->isConnected()) {
                    // Find client handler for this user
                    for (ClientHandler* handler : m_clients.values()) {
                        if (handler->username() == user) {
                            Message msg(Protocol::MSG_USER_LEFT);
                            msg.setUsername(username);
                            msg.setRoomName(roomName);
                            handler->sendMessage(msg);
                            break;
                        }
                    }
                }
            }
        }
    });

    emit roomCreated(roomName);
    qDebug() << "Room created:" << roomName;
    return room;
}

bool ChatServer::joinRoom(const QString& username, const QString& roomName)
{
    Room* room = getRoom(roomName);
    User* user = getUser(username);
    
    if (!room || !user) {
        return false;
    }

    room->addUser(username);
    user->setCurrentRoom(roomName);
    return true;
}

bool ChatServer::leaveRoom(const QString& username, const QString& roomName)
{
    Room* room = getRoom(roomName);
    User* user = getUser(username);
    
    if (!room || !user) {
        return false;
    }

    room->removeUser(username);
    user->setCurrentRoom("");
    return true;
}

QStringList ChatServer::getRoomList() const
{
    return m_rooms.keys();
}

void ChatServer::broadcastToRoom(const QString& roomName, const QString& sender, const QString& message)
{
    Room* room = getRoom(roomName);
    if (!room) {
        return;
    }

    Message roomMsg(Protocol::MSG_ROOM_MESSAGE);
    roomMsg.setUsername(sender);
    roomMsg.setRoomName(roomName);
    roomMsg.setContent(message);

    // Send to all users in the room
    for (const QString& username : room->users()) {
        User* user = getUser(username);
        if (user && user->isConnected()) {
            // Find client handler for this user
            for (ClientHandler* handler : m_clients.values()) {
                if (handler->username() == username) {
                    handler->sendMessage(roomMsg);
                    break;
                }
            }
        }
    }

    emit messageReceived(sender, roomName, message);
    qDebug() << "Message broadcast in" << roomName << "from" << sender << ":" << message;
}

QString ChatServer::generateSessionToken(const QString& username)
{
    return QString("%1_%2").arg(username).arg(QDateTime::currentMSecsSinceEpoch());
}
