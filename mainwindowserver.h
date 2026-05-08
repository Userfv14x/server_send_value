#ifndef MAINWINDOWSERVER_H
#define MAINWINDOWSERVER_H

#include "qobject.h"
#include "qobjectdefs.h"
#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QListWidget>
#include <QLabel>
#include <QMetaObject>

class Server;
class DataProcessor;
class Broadcaster;
class QThread;

class MainWindowServer : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindowServer(QWidget *parent = nullptr);
    ~MainWindowServer();

private slots:
    void toggleServer();
    void appendLog(const QString &text);
    void onClientEvent(const QString &text); // добавление/удаление клиента

private:
    void createThreads();
    void startServerInThread();
    void stopServer();

    QLineEdit *m_portEdit;
    QPushButton *m_startStopBtn;
    QTextEdit *m_logText;
    QListWidget *m_clientList;
    QLabel *m_statusLabel;

    // Объекты, живущие в своих потоках
    QThread *m_serverThread = nullptr;
    QThread *m_processorThread = nullptr;
    QThread *m_broadcasterThread = nullptr;
    Server *m_server = nullptr;
    DataProcessor *m_processor = nullptr;
    Broadcaster *m_broadcaster = nullptr;
};

#endif