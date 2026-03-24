#include "loginwidget.h"
#include "../common/protocol.h"
#include <QMessageBox>
#include <QFont>

LoginWidget::LoginWidget(QWidget *parent)
    : QWidget(parent)
    , m_client(new ChatClient(this))
{
    // Force light theme colors so text is always visible
    setStyleSheet(
        "QWidget { background-color: #ffffff; color: #000000; }"
        "QLineEdit { background-color: #ffffff; color: #000000; border: 1px solid #cccccc; padding: 4px; }"
        "QPushButton { background-color: #e0e0e0; color: #000000; border: 1px solid #aaaaaa; padding: 6px 12px; }"
        "QPushButton:hover { background-color: #d0d0d0; }"
        "QLabel { color: #000000; }"
    );

    // Create UI elements programmatically since we don't have a .ui file yet
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    QLabel* titleLabel = new QLabel("Qt Chat Client", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);

    QFormLayout* formLayout = new QFormLayout();
    
    m_usernameEdit = new QLineEdit(this);
    m_usernameEdit->setPlaceholderText("Enter username");
    formLayout->addRow("Username:", m_usernameEdit);
    
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setPlaceholderText("Enter password");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    formLayout->addRow("Password:", m_passwordEdit);
    
    m_serverEdit = new QLineEdit(this);
    m_serverEdit->setPlaceholderText("localhost");
    m_serverEdit->setText("localhost");
    formLayout->addRow("Server:", m_serverEdit);
    
    m_portEdit = new QLineEdit(this);
    m_portEdit->setPlaceholderText("5000");
    m_portEdit->setText("5000");
    formLayout->addRow("Port:", m_portEdit);
    
    mainLayout->addLayout(formLayout);

    m_statusLabel = new QLabel("", this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setStyleSheet("color: gray;");
    mainLayout->addWidget(m_statusLabel);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    m_loginButton = new QPushButton("Login", this);
    m_registerButton = new QPushButton("Register", this);
    buttonLayout->addWidget(m_loginButton);
    buttonLayout->addWidget(m_registerButton);
    mainLayout->addLayout(buttonLayout);

    mainLayout->addStretch();

    // Connect signals
    connect(m_loginButton, &QPushButton::clicked, this, &LoginWidget::onLoginClicked);
    connect(m_registerButton, &QPushButton::clicked, this, &LoginWidget::onRegisterClicked);
    
    connect(m_client, &ChatClient::connected, this, &LoginWidget::onClientConnected);
    connect(m_client, &ChatClient::disconnected, this, &LoginWidget::onClientDisconnected);
    connect(m_client, &ChatClient::connectionError, this, &LoginWidget::onConnectionError);
    connect(m_client, &ChatClient::loginSuccess, this, &LoginWidget::onLoginSuccess);
    connect(m_client, &ChatClient::loginFailed, this, &LoginWidget::onLoginFailed);

    setWindowTitle("Login - Qt Chat Client");
    resize(400, 300);
}

LoginWidget::~LoginWidget()
{
}

void LoginWidget::onLoginClicked()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();
    QString server = m_serverEdit->text().trimmed();
    bool ok;
    quint16 port = m_portEdit->text().toUShort(&ok);

    if (username.isEmpty()) {
        m_statusLabel->setText("Please enter a username");
        m_statusLabel->setStyleSheet("color: red;");
        return;
    }

    if (password.isEmpty()) {
        m_statusLabel->setText("Please enter a password");
        m_statusLabel->setStyleSheet("color: red;");
        return;
    }

    if (server.isEmpty()) {
        server = "localhost";
    }

    if (!ok || port == 0) {
        port = Protocol::DEFAULT_PORT;
    }

    m_statusLabel->setText("Connecting...");
    m_statusLabel->setStyleSheet("color: blue;");
    m_loginButton->setEnabled(false);
    m_registerButton->setEnabled(false);

    if (!m_client->connectToServer(server, port)) {
        m_statusLabel->setText("Failed to connect");
        m_statusLabel->setStyleSheet("color: red;");
        m_loginButton->setEnabled(true);
        m_registerButton->setEnabled(true);
    }
}

void LoginWidget::onRegisterClicked()
{
    // Registration is the same as login - server will create account if it doesn't exist
    onLoginClicked();
}

void LoginWidget::onClientConnected()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();
    
    m_statusLabel->setText("Authenticating...");
    m_statusLabel->setStyleSheet("color: blue;");
    
    m_client->login(username, password);
}

void LoginWidget::onClientDisconnected()
{
    m_statusLabel->setText("Disconnected");
    m_statusLabel->setStyleSheet("color: red;");
    m_loginButton->setEnabled(true);
    m_registerButton->setEnabled(true);
}

void LoginWidget::onConnectionError(const QString& error)
{
    m_statusLabel->setText("Connection error: " + error);
    m_statusLabel->setStyleSheet("color: red;");
    m_loginButton->setEnabled(true);
    m_registerButton->setEnabled(true);
}

void LoginWidget::onLoginSuccess(const QString& username, const QString& token)
{
    Q_UNUSED(token);
    m_statusLabel->setText("Login successful!");
    m_statusLabel->setStyleSheet("color: green;");
    emit loginSuccessful();
}

void LoginWidget::onLoginFailed(const QString& error)
{
    m_statusLabel->setText("Login failed: " + error);
    m_statusLabel->setStyleSheet("color: red;");
    m_loginButton->setEnabled(true);
    m_registerButton->setEnabled(true);
}

ChatClient* LoginWidget::getClient() const
{
    return m_client;
}
