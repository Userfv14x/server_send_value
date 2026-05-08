#include "dabasemanager.h"
#include "common.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DatabaseManager::DatabaseManager(QObject *parent) : QObject(parent) {}

DatabaseManager::~DatabaseManager()
{
    if (m_writeDb.isOpen()) m_writeDb.close();
    if (m_readDb.isOpen()) m_readDb.close();
}

bool DatabaseManager::initWriteConnection(const QString &conName)
{
    m_writeDb = QSqlDatabase::addDatabase("QSQLITE", conName);
    m_writeDb.setDatabaseName(DB_FILE_NAME);
    if (!m_writeDb.open()) {
        qCritical() << "Write DB open error:" << m_writeDb.lastError();
        return false;
    }
    QSqlQuery wal(m_writeDb);
    wal.exec("PRAGMA journal_mode=WAL");
    QSqlQuery q(m_writeDb);
    return q.exec("CREATE TABLE IF NOT EXISTS packets ("
                  "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                  "sender BLOB, data BLOB, "
                  "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP)");
}

bool DatabaseManager::initReadConnection(const QString &conName)
{
    m_readDb = QSqlDatabase::addDatabase("QSQLITE", conName);
    m_readDb.setDatabaseName(DB_FILE_NAME);
    if (!m_readDb.open()) {
        qCritical() << "Read DB open error:" << m_readDb.lastError();
        return false;
    }
    return true;
}

bool DatabaseManager::insertPacket(const QByteArray &sender, const QByteArray &data)
{
    QSqlQuery q(m_writeDb);
    q.prepare("INSERT INTO packets (sender, data) VALUES (?, ?)");
    q.addBindValue(sender);
    q.addBindValue(data);
    if (!q.exec()) {
        qWarning() << "Insert error:" << q.lastError();
        return false;
    }
    m_lastInsertedId = q.lastInsertId().toLongLong();
    return true;
}

QVector<QPair<QByteArray,QByteArray>> DatabaseManager::fetchPacketsSince(qint64 lastId)
{
    QVector<QPair<QByteArray,QByteArray>> res;
    QSqlQuery q(m_readDb);
    q.prepare("SELECT sender, data FROM packets WHERE id > ? ORDER BY id ASC");
    q.addBindValue(lastId);
    if (q.exec()) {
        while (q.next())
            res.append({q.value(0).toByteArray(), q.value(1).toByteArray()});
    }
    return res;
}

qint64 DatabaseManager::lastInsertRowId() const { return m_lastInsertedId; }

qint64 DatabaseManager::maxId()
{
    QSqlQuery q(m_readDb);
    if (q.exec("SELECT MAX(id) FROM packets") && q.next())
        return q.value(0).toLongLong();
    return 0;
}