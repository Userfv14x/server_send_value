#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QVector>
#include <QPair>

class DatabaseManager : public QObject
{
    Q_OBJECT
public:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();

    bool initWriteConnection(const QString &conName);
    bool initReadConnection(const QString &conName);

    bool insertPacket(const QByteArray &sender, const QByteArray &data);
    QVector<QPair<QByteArray,QByteArray>> fetchPacketsSince(qint64 lastId);
    qint64 lastInsertRowId() const;
    qint64 maxId();

private:
    QSqlDatabase m_writeDb;
    QSqlDatabase m_readDb;
    qint64 m_lastInsertedId = 0;
};

#endif