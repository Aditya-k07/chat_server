#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include "chatclient.h"

class LoginWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWidget(QWidget *parent = nullptr);
    ~LoginWidget();
    
    ChatClient* getClient() const;

signals:
    void loginSuccessful();

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void onClientConnected();
    void onClientDisconnected();
    void onConnectionError(const QString& error);
    void onLoginSuccess(const QString& username, const QString& token);
    void onLoginFailed(const QString& error);

private:
    ChatClient* m_client;
    QLineEdit* m_usernameEdit;
    QLineEdit* m_passwordEdit;
    QLineEdit* m_serverEdit;
    QLineEdit* m_portEdit;
    QPushButton* m_loginButton;
    QPushButton* m_registerButton;
    QLabel* m_statusLabel;
};

#endif // LOGINWIDGET_H
