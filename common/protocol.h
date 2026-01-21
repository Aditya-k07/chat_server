#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <QString>

namespace Protocol {
    // Message types
    const QString MSG_LOGIN = "LOGIN";
    const QString MSG_LOGIN_RESPONSE = "LOGIN_RESPONSE";
    const QString MSG_CREATE_ROOM = "CREATE_ROOM";
    const QString MSG_JOIN_ROOM = "JOIN_ROOM";
    const QString MSG_LEAVE_ROOM = "LEAVE_ROOM";
    const QString MSG_LIST_ROOMS = "LIST_ROOMS";
    const QString MSG_LIST_USERS = "LIST_USERS";
    const QString MSG_CHAT_MESSAGE = "CHAT_MESSAGE";
    const QString MSG_ROOM_MESSAGE = "ROOM_MESSAGE";
    const QString MSG_ERROR = "ERROR";
    const QString MSG_ROOM_LIST = "ROOM_LIST";
    const QString MSG_USER_LIST = "USER_LIST";
    const QString MSG_USER_JOINED = "USER_JOINED";
    const QString MSG_USER_LEFT = "USER_LEFT";

    // Response status
    const QString STATUS_SUCCESS = "SUCCESS";
    const QString STATUS_ERROR = "ERROR";

    // Default server port
    const quint16 DEFAULT_PORT = 5000;
}

#endif // PROTOCOL_H
