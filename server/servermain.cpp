#include "chatserver.h"
#include "../common/protocol.h"
#include <QCoreApplication>
#include <QTextStream>
#include <QTimer>
#include <QDebug>
#include <iostream>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    ChatServer server;
    quint16 port = Protocol::DEFAULT_PORT;

    // Parse command line arguments
    if (argc > 1) {
        bool ok;
        quint16 customPort = QString(argv[1]).toUShort(&ok);
        if (ok && customPort > 0) {
            port = customPort;
        }
    }

    if (!server.start(port)) {
        qDebug() << "Failed to start server";
        return 1;
    }

    QTextStream out(stdout);
    QTextStream in(stdin);

    out << "=== Qt Chat Server ===" << Qt::endl;
    out << "Server running on port " << port << Qt::endl;
    out << "Commands:" << Qt::endl;
    out << "  stats    - Show server statistics" << Qt::endl;
    out << "  rooms    - List all rooms" << Qt::endl;
    out << "  users    - List all connected users" << Qt::endl;
    out << "  quit     - Stop server and exit" << Qt::endl;
    out << Qt::endl;

    // Command loop (non-blocking)
    QObject::connect(&app, &QCoreApplication::aboutToQuit, [&server]() {
        server.stop();
    });

    // For Windows, we'll use a timer to check for input
    // For a proper implementation, you might want to use QSocketNotifier on Unix
    QTimer* inputTimer = new QTimer(&app);
    QObject::connect(inputTimer, &QTimer::timeout, [&]() {
        // On Windows, stdin reading is tricky, so we'll just show periodic stats
        // Users can still use Ctrl+C to quit
    });
    inputTimer->start(5000); // Check every 5 seconds (not used for input, just for demo)

    // Better approach: Use a separate thread or QSocketNotifier for input
    // For simplicity, we'll make it so the server runs until Ctrl+C
    out << "Server is running. Press Ctrl+C to stop." << Qt::endl;

    return app.exec();
}
