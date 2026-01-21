#include "chatclient.h"
#include "../common/protocol.h"
#include <QHostAddress>
#include <QJsonDocument>
#include <QDebug>

ChatClient::ChatClient(QObject* parent)
    : QObject(parent)
    , m_socket(nullptr)
    , m_username("")
    , m_sessionToken("")
    , m_authenticated(false)
    , m_currentRoom("")
{
    m_socket = new QTcpSocket(this);
    connect(m_socket, &QTcpSocket::connected, this, &ChatClient::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &ChatClient::onDisconnected);
    connect(m_socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
            this, &ChatClient::onError);
    connect(m_socket, &QTcpSocket::readyRead, this, &ChatClient::onReadyRead);
}

ChatClient::~ChatClient()
{
    disconnectFromServer();
}

bool ChatClient::connectToServer(const QString& host, quint16 port)
{
    if (isConnected()) {
        disconnectFromServer();
    }

    m_socket->connectToHost(host, port);
    return true;
}

void ChatClient::disconnectFromServer()
{
    if (m_socket) {
        m_socket->disconnectFromHost();
    }
    m_authenticated = false;
    m_username = "";
    m_sessionToken = "";
    m_currentRoom = "";
}

void ChatClient::onConnected()
{
    qDebug() << "Connected to server";
    emit connected();
}

void ChatClient::onDisconnected()
{
    qDebug() << "Disconnected from server";
    m_authenticated = false;
    m_currentRoom = "";
    emit disconnected();
}

void ChatClient::onError(QAbstractSocket::SocketError error)
{
    QString errorString = m_socket->errorString();
    qDebug() << "Connection error:" << errorString;
    emit connectionError(errorString);
}

void ChatClient::onReadyRead()
{
    m_buffer.append(m_socket->readAll());

    // Process complete JSON messages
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
                handleMessage(message);
            }
        }
    }
}

void ChatClient::handleMessage(const Message& message)
{
    QString type = message.type();

    if (type == Protocol::MSG_LOGIN_RESPONSE) {
        if (message.status() == Protocol::STATUS_SUCCESS) {
            m_authenticated = true;
            m_username = message.username();
            m_sessionToken = message.sessionToken();
            emit loginSuccess(m_username, m_sessionToken);
        } else {
            m_authenticated = false;
            emit loginFailed(message.errorMessage());
        }
    } else if (type == Protocol::MSG_CREATE_ROOM) {
        if (message.status() == Protocol::STATUS_SUCCESS) {
            emit roomCreated(message.roomName());
        } else {
            emit errorReceived(message.errorMessage());
        }
    } else if (type == Protocol::MSG_JOIN_ROOM) {
        if (message.status() == Protocol::STATUS_SUCCESS) {
            m_currentRoom = message.roomName();
            emit roomJoined(m_currentRoom);
        } else {
            emit errorReceived(message.errorMessage());
        }
    } else if (type == Protocol::MSG_LEAVE_ROOM) {
        if (message.status() == Protocol::STATUS_SUCCESS) {
            m_currentRoom = "";
            emit roomLeft();
        } else {
            emit errorReceived(message.errorMessage());
        }
    } else if (type == Protocol::MSG_ROOM_LIST) {
        emit roomListReceived(message.roomList());
    } else if (type == Protocol::MSG_USER_LIST) {
        emit userListReceived(message.userList());
    } else if (type == Protocol::MSG_USER_JOINED) {
        emit userJoined(message.username());
    } else if (type == Protocol::MSG_USER_LEFT) {
        emit userLeft(message.username());
    } else if (type == Protocol::MSG_ROOM_MESSAGE) {
        emit messageReceived(message.username(), message.content());
    } else if (type == Protocol::MSG_ERROR) {
        emit errorReceived(message.errorMessage());
    }
}

void ChatClient::login(const QString& username, const QString& password)
{
    Message msg(Protocol::MSG_LOGIN);
    msg.setUsername(username);
    msg.setPassword(password);
    sendMessage(msg);
}

void ChatClient::createRoom(const QString& roomName, const QString& description)
{
    Message msg(Protocol::MSG_CREATE_ROOM);
    msg.setRoomName(roomName);
    msg.setRoomDescription(description);
    sendMessage(msg);
}

void ChatClient::joinRoom(const QString& roomName)
{
    Message msg(Protocol::MSG_JOIN_ROOM);
    msg.setRoomName(roomName);
    sendMessage(msg);
}

void ChatClient::leaveRoom()
{
    Message msg(Protocol::MSG_LEAVE_ROOM);
    sendMessage(msg);
}

void ChatClient::listRooms()
{
    Message msg(Protocol::MSG_LIST_ROOMS);
    sendMessage(msg);
}

void ChatClient::listUsers()
{
    Message msg(Protocol::MSG_LIST_USERS);
    sendMessage(msg);
}

void ChatClient::sendMessage(const QString& message)
{
    Message msg(Protocol::MSG_CHAT_MESSAGE);
    msg.setContent(message);
    sendMessage(msg);
}

void ChatClient::sendMessage(const Message& message)
{
    if (m_socket && m_socket->state() == QAbstractSocket::ConnectedState) {
        QByteArray data = message.toByteArray();
        m_socket->write(data);
        m_socket->flush();
    }
}
