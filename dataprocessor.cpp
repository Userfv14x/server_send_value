#include "DataProcessor.h"
#include "common.h"
#include "dabasemanager.h"
#include <QDebug>

DataProcessor::DataProcessor(QObject *parent) : QObject(parent)
{
    m_db = new DatabaseManager(this);
    if (!m_db->initWriteConnection(DB_CONNECTION_WRITE))
        qFatal("Cannot init write DB");
}

DataProcessor::~DataProcessor() {}

void DataProcessor::processIncomingData(const QByteArray &peerInfo, const QByteArray &data)
{
    if (m_db->insertPacket(peerInfo, data)) {
        qint64 id = m_db->lastInsertRowId();
        emit packetSaved(id);
        emit logMessage(QString("Stored: %1 -> %2 bytes").arg(QString::fromUtf8(peerInfo)).arg(data.size()));
    } else {
        emit logMessage("DB insert error");
    }
}