#ifndef BROADCASTER_H
#define BROADCASTER_H

#include <QObject>
#include <QTimer>

class DatabaseManager;

class Broadcaster : public QObject
{
    Q_OBJECT
public:
    explicit Broadcaster(QObject *parent = nullptr);
    ~Broadcaster();

    void start(int intervalMs);

signals:
    void broadcastData(const QByteArray &data);
    void logMessage(const QString &msg);

private slots:
    void onTimeout();

private:
    QTimer *m_timer;
    DatabaseManager *m_db;
    qint64 m_lastBroadcastId = 0;
};

#endif