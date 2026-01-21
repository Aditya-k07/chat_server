#include <QCoreApplication>
#include <QTcpServer>
#include <QTcpSocket>
#include <QDebug>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QTcpServer server;

    QObject::connect(&server, &QTcpServer::newConnection, [&]() {
        QTcpSocket *client = server.nextPendingConnection();
        qDebug() << "Client connected!";

        // Event loop watches this socket:
        QObject::connect(client, &QTcpSocket::readyRead, [=]() {
            QByteArray data = client->readAll();
            qDebug() << "Client says:" << data;
        });
    });

    server.listen(QHostAddress::LocalHost, 5000);
    qDebug() << "Server running on port 5000";

    return app.exec();   // event loop watches sockets & connections
}
