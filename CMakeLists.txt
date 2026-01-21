cmake_minimum_required(VERSION 3.16)

project(test_1 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt components
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Network Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Network Widgets)

# Common source files
set(COMMON_SOURCES
    common/message.cpp
    common/message.h
    common/protocol.h
)

# Server sources
set(SERVER_SOURCES
    ${COMMON_SOURCES}
    server/chatserver.cpp
    server/chatserver.h
    server/clienthandler.cpp
    server/clienthandler.h
    server/room.cpp
    server/room.h
    server/user.cpp
    server/user.h
    server/servermain.cpp
)

# Client sources
set(CLIENT_SOURCES
    ${COMMON_SOURCES}
    client/chatclient.cpp
    client/chatclient.h
    client/loginwidget.cpp
    client/loginwidget.h
    client/mainwindow.cpp
    client/mainwindow.h
    client/clientmain.cpp
)

# Build server executable
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(chat_server
        MANUAL_FINALIZATION
        ${SERVER_SOURCES}
    )
else()
    add_executable(chat_server
        ${SERVER_SOURCES}
    )
endif()

target_link_libraries(chat_server PRIVATE 
    Qt${QT_VERSION_MAJOR}::Core 
    Qt${QT_VERSION_MAJOR}::Network
)

# Build client executable
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(chat_client
        MANUAL_FINALIZATION
        ${CLIENT_SOURCES}
        main.cpp
    )
else()
    add_executable(chat_client
        ${CLIENT_SOURCES}
    )
endif()

target_link_libraries(chat_client PRIVATE 
    Qt${QT_VERSION_MAJOR}::Core 
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Widgets
)

# Set properties for client (GUI application)
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.chat_client)
endif()
set_target_properties(chat_client PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# Finalize Qt 6 executables
if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(chat_server)
    qt_finalize_executable(chat_client)
endif()

# Installation
include(GNUInstallDirs)
install(TARGETS chat_server chat_client
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
