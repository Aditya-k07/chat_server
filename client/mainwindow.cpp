#include "mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QDateTime>
#include <QScrollBar>
#include <QModelIndex>
#include <QStatusBar>

MainWindow::MainWindow(ChatClient* client, QWidget *parent)
    : QMainWindow(parent)
    , ui(nullptr)
    , m_client(client)
    , m_chatDisplay(nullptr)
    , m_messageInput(nullptr)
    , m_sendButton(nullptr)
    , m_roomList(nullptr)
    , m_userList(nullptr)
    , m_createRoomButton(nullptr)
    , m_leaveRoomButton(nullptr)
    , m_refreshRoomsButton(nullptr)
    , m_refreshUsersButton(nullptr)
    , m_currentRoomLabel(nullptr)
    , m_statusLabel(nullptr)
    , m_currentRoom("")
{
    setupUI();
    
    // Connect ChatClient signals
    connect(m_client, &ChatClient::roomListReceived, this, &MainWindow::onRoomListReceived);
    connect(m_client, &ChatClient::userListReceived, this, &MainWindow::onUserListReceived);
    connect(m_client, &ChatClient::userJoined, this, &MainWindow::onUserJoined);
    connect(m_client, &ChatClient::userLeft, this, &MainWindow::onUserLeft);
    connect(m_client, &ChatClient::messageReceived, this, &MainWindow::onMessageReceived);
    connect(m_client, &ChatClient::roomJoined, this, &MainWindow::onRoomJoined);
    connect(m_client, &ChatClient::roomLeft, this, &MainWindow::onRoomLeft);
    connect(m_client, &ChatClient::roomCreated, this, &MainWindow::onRoomCreated);
    connect(m_client, &ChatClient::errorReceived, this, &MainWindow::onErrorReceived);
    connect(m_client, &ChatClient::disconnected, this, &MainWindow::onDisconnected);

    // Request initial room list
    m_client->listRooms();
    
    setWindowTitle("Qt Chat Client - " + m_client->username());
    resize(1000, 700);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // Force light theme colors so text is always visible
    setStyleSheet(
        "QWidget { background-color: #ffffff; color: #000000; }"
        "QLineEdit { background-color: #ffffff; color: #000000; border: 1px solid #cccccc; padding: 4px; }"
        "QTextEdit { background-color: #ffffff; color: #000000; }"
        "QPushButton { background-color: #e0e0e0; color: #000000; border: 1px solid #aaaaaa; padding: 6px 12px; }"
        "QPushButton:hover { background-color: #d0d0d0; }"
        "QPushButton:disabled { background-color: #f0f0f0; color: #999999; }"
        "QListWidget { background-color: #ffffff; color: #000000; }"
        "QLabel { color: #000000; }"
        "QStatusBar { background-color: #f0f0f0; color: #000000; }"
        "QMenuBar { background-color: #f0f0f0; color: #000000; }"
    );

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    
    // Left panel: Rooms
    QWidget* leftPanel = new QWidget(this);
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    
    QLabel* roomsLabel = new QLabel("Rooms", this);
    roomsLabel->setStyleSheet("font-weight: bold; font-size: 12pt;");
    leftLayout->addWidget(roomsLabel);
    
    m_roomList = new QListWidget(this);
    leftLayout->addWidget(m_roomList);
    
    QHBoxLayout* roomButtonLayout = new QHBoxLayout();
    m_createRoomButton = new QPushButton("Create Room", this);
    m_refreshRoomsButton = new QPushButton("Refresh", this);
    roomButtonLayout->addWidget(m_createRoomButton);
    roomButtonLayout->addWidget(m_refreshRoomsButton);
    leftLayout->addLayout(roomButtonLayout);
    
    connect(m_roomList, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* item) {
        if (item) {
            m_client->joinRoom(item->text());
        }
    });
    connect(m_createRoomButton, &QPushButton::clicked, this, &MainWindow::onCreateRoomClicked);
    connect(m_refreshRoomsButton, &QPushButton::clicked, this, &MainWindow::onRefreshRoomsClicked);
    
    // Center panel: Chat
    QWidget* centerPanel = new QWidget(this);
    QVBoxLayout* centerLayout = new QVBoxLayout(centerPanel);
    
    m_currentRoomLabel = new QLabel("Not in a room", this);
    m_currentRoomLabel->setStyleSheet("font-weight: bold; font-size: 11pt; padding: 5px; background-color: #f0f0f0;");
    centerLayout->addWidget(m_currentRoomLabel);
    
    m_chatDisplay = new QTextEdit(this);
    m_chatDisplay->setReadOnly(true);
    m_chatDisplay->setStyleSheet("background-color: white;");
    centerLayout->addWidget(m_chatDisplay);
    
    QHBoxLayout* inputLayout = new QHBoxLayout();
    m_messageInput = new QLineEdit(this);
    m_messageInput->setPlaceholderText("Type your message...");
    m_sendButton = new QPushButton("Send", this);
    inputLayout->addWidget(m_messageInput);
    inputLayout->addWidget(m_sendButton);
    centerLayout->addLayout(inputLayout);
    
    m_leaveRoomButton = new QPushButton("Leave Room", this);
    m_leaveRoomButton->setEnabled(false);
    centerLayout->addWidget(m_leaveRoomButton);
    
    connect(m_sendButton, &QPushButton::clicked, this, &MainWindow::onSendClicked);
    connect(m_messageInput, &QLineEdit::returnPressed, this, &MainWindow::onMessageInputReturnPressed);
    connect(m_leaveRoomButton, &QPushButton::clicked, this, &MainWindow::onLeaveRoomClicked);
    
    // Right panel: Users
    QWidget* rightPanel = new QWidget(this);
    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);
    
    QLabel* usersLabel = new QLabel("Users in Room", this);
    usersLabel->setStyleSheet("font-weight: bold; font-size: 12pt;");
    rightLayout->addWidget(usersLabel);
    
    m_userList = new QListWidget(this);
    rightLayout->addWidget(m_userList);
    
    m_refreshUsersButton = new QPushButton("Refresh", this);
    rightLayout->addWidget(m_refreshUsersButton);
    
    connect(m_refreshUsersButton, &QPushButton::clicked, this, &MainWindow::onRefreshUsersClicked);
    
    // Status bar
    m_statusLabel = new QLabel("Connected", this);
    statusBar()->addWidget(m_statusLabel);
    
    // Add panels to main layout
    mainLayout->addWidget(leftPanel, 1);
    mainLayout->addWidget(centerPanel, 3);
    mainLayout->addWidget(rightPanel, 1);
    
    leftPanel->setMaximumWidth(200);
    rightPanel->setMaximumWidth(200);
}

void MainWindow::onSendClicked()
{
    QString message = m_messageInput->text().trimmed();
    if (message.isEmpty() || m_currentRoom.isEmpty()) {
        return;
    }
    
    m_client->sendMessage(message);
    m_messageInput->clear();
}

void MainWindow::onMessageInputReturnPressed()
{
    onSendClicked();
}

void MainWindow::onRoomListDoubleClicked(const QModelIndex& index)
{
    QString roomName = index.data().toString();
    m_client->joinRoom(roomName);
}

void MainWindow::onCreateRoomClicked()
{
    bool ok;
    QString roomName = QInputDialog::getText(this, "Create Room", "Room name:", QLineEdit::Normal, "", &ok);
    if (ok && !roomName.isEmpty()) {
        QString description = QInputDialog::getText(this, "Create Room", "Room description (optional):", QLineEdit::Normal, "", &ok);
        m_client->createRoom(roomName, description);
    }
}

void MainWindow::onLeaveRoomClicked()
{
    if (!m_currentRoom.isEmpty()) {
        m_client->leaveRoom();
    }
}

void MainWindow::onRefreshRoomsClicked()
{
    m_client->listRooms();
}

void MainWindow::onRefreshUsersClicked()
{
    if (!m_currentRoom.isEmpty()) {
        m_client->listUsers();
    }
}

void MainWindow::onRoomListReceived(const QStringList& rooms)
{
    m_roomList->clear();
    for (const QString& room : rooms) {
        m_roomList->addItem(room);
    }
}

void MainWindow::onUserListReceived(const QStringList& users)
{
    m_userList->clear();
    for (const QString& user : users) {
        m_userList->addItem(user);
    }
}

void MainWindow::onUserJoined(const QString& username)
{
    if (username != m_client->username()) {
        appendMessage("System", username + " joined the room", "blue");
    }
    m_client->listUsers(); // Refresh user list
}

void MainWindow::onUserLeft(const QString& username)
{
    if (username != m_client->username()) {
        appendMessage("System", username + " left the room", "blue");
    }
    m_client->listUsers(); // Refresh user list
}

void MainWindow::onMessageReceived(const QString& sender, const QString& message)
{
    QString color = (sender == m_client->username()) ? "green" : "black";
    appendMessage(sender, message, color);
}

void MainWindow::onRoomJoined(const QString& roomName)
{
    m_currentRoom = roomName;
    m_currentRoomLabel->setText("Room: " + roomName);
    m_leaveRoomButton->setEnabled(true);
    m_messageInput->setEnabled(true);
    m_sendButton->setEnabled(true);
    clearChat();
    appendMessage("System", "Joined room: " + roomName, "green");
    m_client->listUsers();
}

void MainWindow::onRoomLeft()
{
    m_currentRoom = "";
    m_currentRoomLabel->setText("Not in a room");
    m_leaveRoomButton->setEnabled(false);
    m_messageInput->setEnabled(false);
    m_sendButton->setEnabled(false);
    m_userList->clear();
    clearChat();
    appendMessage("System", "Left the room", "blue");
}

void MainWindow::onRoomCreated(const QString& roomName)
{
    appendMessage("System", "Room created: " + roomName, "green");
    m_client->listRooms(); // Refresh room list
}

void MainWindow::onErrorReceived(const QString& error)
{
    QMessageBox::warning(this, "Error", error);
    appendMessage("System", "Error: " + error, "red");
}

void MainWindow::onDisconnected()
{
    m_statusLabel->setText("Disconnected");
    QMessageBox::warning(this, "Disconnected", "Connection to server lost.");
    close();
}

void MainWindow::appendMessage(const QString& sender, const QString& message, const QString& color)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString html = QString("<span style='color: gray;'>[%1]</span> <span style='color: %2; font-weight: bold;'>%3:</span> %4<br>")
                   .arg(timestamp, color, sender, message.toHtmlEscaped());
    
    m_chatDisplay->append(html);
    
    // Auto-scroll to bottom
    QScrollBar* scrollBar = m_chatDisplay->verticalScrollBar();
    scrollBar->setValue(scrollBar->maximum());
}

void MainWindow::updateRoomList()
{
    m_client->listRooms();
}

void MainWindow::updateUserList()
{
    if (!m_currentRoom.isEmpty()) {
        m_client->listUsers();
    }
}

void MainWindow::clearChat()
{
    m_chatDisplay->clear();
}
