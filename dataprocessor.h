#ifndef DATAPROCESSOR_H
#define DATAPROCESSOR_H

#include <QObject>

class DatabaseManager;

class DataProcessor : public QObject
{
    Q_OBJECT
public:
    explicit DataProcessor(QObject *parent = nullptr);
    ~DataProcessor();

public slots:
    void processIncomingData(const QByteArray &peerInfo, const QByteArray &data);

signals:
    void packetSaved(qint64 lastId);
    void logMessage(const QString &msg); // для GUI

private:
    DatabaseManager *m_db;
};

#endif