#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QLabel>
#include "chatclient.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(ChatClient* client, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSendClicked();
    void onMessageInputReturnPressed();
    void onRoomListDoubleClicked(const QModelIndex& index);
    void onCreateRoomClicked();
    void onLeaveRoomClicked();
    void onRefreshRoomsClicked();
    void onRefreshUsersClicked();
    
    // ChatClient signals
    void onRoomListReceived(const QStringList& rooms);
    void onUserListReceived(const QStringList& users);
    void onUserJoined(const QString& username);
    void onUserLeft(const QString& username);
    void onMessageReceived(const QString& sender, const QString& message);
    void onRoomJoined(const QString& roomName);
    void onRoomLeft();
    void onRoomCreated(const QString& roomName);
    void onErrorReceived(const QString& error);
    void onDisconnected();

private:
    void setupUI();
    void appendMessage(const QString& sender, const QString& message, const QString& color = "black");
    void updateRoomList();
    void updateUserList();
    void clearChat();

    Ui::MainWindow *ui;
    ChatClient* m_client;
    
    // UI Components
    QTextEdit* m_chatDisplay;
    QLineEdit* m_messageInput;
    QPushButton* m_sendButton;
    QListWidget* m_roomList;
    QListWidget* m_userList;
    QPushButton* m_createRoomButton;
    QPushButton* m_leaveRoomButton;
    QPushButton* m_refreshRoomsButton;
    QPushButton* m_refreshUsersButton;
    QLabel* m_currentRoomLabel;
    QLabel* m_statusLabel;
    
    QString m_currentRoom;
};

#endif // MAINWINDOW_H
