#ifndef CLIENTHANDLER_H
#define CLIENTHANDLER_H

#include <QObject>
#include <QTcpSocket>

class ClientHandler : public QObject
{
    Q_OBJECT
public:
    explicit ClientHandler(qintptr socketDescriptor, QObject *parent = nullptr);
    ~ClientHandler();

signals:
    void dataReceived(const QByteArray &peerInfo, const QByteArray &data);
    void disconnected(qintptr descriptor);

public slots:
    void sendData(const QByteArray &data); // вызывается из чужого потока через QueuedConnection

private slots:
    void onReadyRead();
    void onDisconnected();

private:
    QTcpSocket *m_socket;
    qintptr m_descriptor;
};

#endif