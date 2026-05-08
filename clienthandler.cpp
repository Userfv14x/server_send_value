#include "ClientHandler.h"
#include <QHostAddress>
#include <QThread>

ClientHandler::ClientHandler(qintptr socketDescriptor, QObject *parent)
    : QObject(parent), m_socket(new QTcpSocket(this)), m_descriptor(socketDescriptor)
{
    if (!m_socket->setSocketDescriptor(m_descriptor)) {
        qWarning() << "Failed to set descriptor" << m_descriptor;
        return;
    }
    connect(m_socket, &QTcpSocket::readyRead, this, &ClientHandler::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientHandler::onDisconnected);

    qDebug() << "Client connected:" << m_socket->peerAddress().toString() << m_socket->peerPort();
}

ClientHandler::~ClientHandler()
{
    m_socket->close();
}

void ClientHandler::sendData(const QByteArray &data)
{
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->write(data);
        m_socket->flush();
    }
}

void ClientHandler::onReadyRead()
{
    QByteArray data = m_socket->readAll();
    QByteArray peer = QString("%1:%2")
                          .arg(m_socket->peerAddress().toString())
                          .arg(m_socket->peerPort()).toUtf8();
    emit dataReceived(peer, data);
}

void ClientHandler::onDisconnected()
{
    qDebug() << "Client disconnected:" << m_descriptor;
    emit disconnected(m_descriptor);
    deleteLater();
}