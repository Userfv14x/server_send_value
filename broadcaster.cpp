#include "Broadcaster.h"
#include "dabasemanager.h"
#include "common.h"

Broadcaster::Broadcaster(QObject *parent) : QObject(parent), m_timer(new QTimer(this))
{
    m_db = new DatabaseManager(this);
    if (!m_db->initReadConnection(DB_CONNECTION_READ))
        qFatal("Cannot init read DB");
    connect(m_timer, &QTimer::timeout, this, &Broadcaster::onTimeout);
}

Broadcaster::~Broadcaster()
{
    m_timer->stop();
}

void Broadcaster::start(int intervalMs)
{
    m_timer->start(intervalMs);
}

void Broadcaster::onTimeout()
{
    auto packets = m_db->fetchPacketsSince(m_lastBroadcastId);
    if (!packets.isEmpty()) {
        QByteArray combined;
        for (const auto &p : packets)
            combined += p.first + ": " + p.second + "\n";
        emit broadcastData(combined);
        m_lastBroadcastId = m_db->maxId();
        emit logMessage(QString("Broadcasted %1 packets").arg(packets.size()));
    }
}