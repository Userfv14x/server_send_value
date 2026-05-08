#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QMap>

class ClientHandler;
class QThread;

class Server : public QObject
{
    Q_OBJECT
public:
    explicit Server(quint16 port, QObject *parent = nullptr);
    ~Server();

    bool start();
    void stop();

signals:
    void newConnection(ClientHandler *handler); // транслирует сигнал dataReceived от обработчика
    void clientConnected(const QString &peer);
    void clientDisconnected(const QString &peer);

public slots:
    void broadcastNow(const QByteArray &data);

private slots:
    void onNewConnection();
    void onClientDisconnected(qintptr descriptor);

private:
    QTcpServer *m_tcpServer;
    quint16 m_port;
    // descriptor -> (handler, thread)
    QMap<qintptr, QPair<ClientHandler*, QThread*>> m_clients;
};

#endif