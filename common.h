#ifndef COMMON_H
#define COMMON_H

#include <QtGlobal>

constexpr quint16 DEFAULT_PORT = 2323;
constexpr int BROADCAST_INTERVAL_MS = 5000; // 5 секунд

#define DB_CONNECTION_WRITE "writer"
#define DB_CONNECTION_READ  "reader"
#define DB_FILE_NAME "packets.db"

#endif // COMMON_H