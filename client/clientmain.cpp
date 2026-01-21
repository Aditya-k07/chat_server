#include "loginwidget.h"
#include "mainwindow.h"
#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    LoginWidget loginWidget;
    loginWidget.show();

    MainWindow* mainWindow = nullptr;

    // Connect login success to show main window
    QObject::connect(&loginWidget, &LoginWidget::loginSuccessful, [&]() {
        if (!mainWindow) {
            ChatClient* client = loginWidget.getClient();
            mainWindow = new MainWindow(client);
            mainWindow->show();
            loginWidget.hide();
        }
    });

    int result = app.exec();

    if (mainWindow) {
        delete mainWindow;
    }

    return result;
}
