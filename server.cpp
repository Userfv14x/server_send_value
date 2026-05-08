#include "Server.h"
#include "ClientHandler.h"
#include <QThread>
#include <QHostAddress>

Server::Server(quint16 port, QObject *parent)
    : QObject(parent), m_tcpServer(new QTcpServer(this)), m_port(port)
{
    connect(m_tcpServer, &QTcpServer::newConnection, this, &Server::onNewConnection);
}

Server::~Server()
{
    stop();
}

bool Server::start()
{
    if (!m_tcpServer->listen(QHostAddress::Any, m_port)) {
        qWarning() << "Server listen failed:" << m_tcpServer->errorString();
        return false;
    }
    qDebug() << "Server listening on port" << m_port;
    return true;
}

void Server::stop()
{
    m_tcpServer->close();
    // Завершаем все потоки обработчиков
    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        QThread *thread = it.value().second;
        thread->quit();
        thread->wait(3000);
        thread->deleteLater();
        it.value().first->deleteLater();
    }
    m_clients.clear();
}

void Server::onNewConnection()
{
    while (m_tcpServer->hasPendingConnections()) {
        QTcpSocket *socket = m_tcpServer->nextPendingConnection();
        qintptr desc = socket->socketDescriptor();
        socket->deleteLater(); // сокет пересоздадим в потоке обработчика

        QThread *thread = new QThread(this);
        ClientHandler *handler = new ClientHandler(desc); // без parent, переместим
        handler->moveToThread(thread);

        connect(thread, &QThread::finished, handler, &QObject::deleteLater);
        connect(handler, &ClientHandler::disconnected, this, &Server::onClientDisconnected);

        // Пересылаем dataReceived наружу с информацией об обработчике
        connect(handler, &ClientHandler::dataReceived, this, [this, handler](const QByteArray &peer, const QByteArray &data) {
            emit newConnection(handler);   // чтобы DataProcessor знал, от кого данные
            // для GUI отправляем сигнал с peer-строкой
            emit clientConnected(peer);    // используем также для лога
        });

        thread->start();
        m_clients.insert(desc, {handler, thread});
        emit clientConnected(QString("Connected: %1").arg(desc)); // временно
    }
}

void Server::onClientDisconnected(qintptr descriptor)
{
    auto it = m_clients.find(descriptor);
    if (it != m_clients.end()) {
        QThread *thread = it.value().second;
        ClientHandler *handler = it.value().first;
        // Удаляем из карты до завершения потока, чтобы broadcastNow не слал данные
        m_clients.erase(it);
        thread->quit();
        thread->wait(3000);
        thread->deleteLater();
        handler->deleteLater();
        emit clientDisconnected(QString("Disconnected: %1").arg(descriptor));
    }
}

void Server::broadcastNow(const QByteArray &data)
{
    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        ClientHandler *handler = it.value().first;
        QMetaObject::invokeMethod(handler, "sendData", Qt::QueuedConnection,
                                  Q_ARG(QByteArray, data));
    }
}