#include "MainWindowServer.h"
#include "Server.h"
#include "DataProcessor.h"
#include "Broadcaster.h"
#include "common.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QThread>
#include <QMessageBox>
#include <QApplication>

MainWindowServer::MainWindowServer(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Сервер (многопоточный)");

    auto *central = new QWidget;
    setCentralWidget(central);
    auto *layout = new QVBoxLayout(central);

    // Верхняя панель управления
    auto *topLayout = new QHBoxLayout();
    topLayout->addWidget(new QLabel("Порт:"));
    m_portEdit = new QLineEdit(QString::number(DEFAULT_PORT));
    m_portEdit->setMaximumWidth(80);
    topLayout->addWidget(m_portEdit);
    m_startStopBtn = new QPushButton("Запустить сервер");
    topLayout->addWidget(m_startStopBtn);
    m_statusLabel = new QLabel("Остановлен");
    topLayout->addWidget(m_statusLabel);
    topLayout->addStretch();
    layout->addLayout(topLayout);

    // Список клиентов и лог
    auto *midLayout = new QHBoxLayout();
    m_clientList = new QListWidget;
    m_clientList->setMaximumWidth(200);
    midLayout->addWidget(new QLabel("Клиенты:"));
    midLayout->addWidget(m_clientList);

    m_logText = new QTextEdit;
    m_logText->setReadOnly(true);
    midLayout->addWidget(m_logText);
    layout->addLayout(midLayout);

    connect(m_startStopBtn, &QPushButton::clicked, this, &MainWindowServer::toggleServer);
}

MainWindowServer::~MainWindowServer()
{
    stopServer();
}

void MainWindowServer::toggleServer()
{
    if (m_serverThread && m_serverThread->isRunning()) {
        stopServer();
    } else {
        startServerInThread();
    }
}

void MainWindowServer::createThreads()
{
    m_serverThread = new QThread(this);
    m_processorThread = new QThread(this);
    m_broadcasterThread = new QThread(this);

    m_server = new Server(m_portEdit->text().toUShort());
    m_processor = new DataProcessor();
    m_broadcaster = new Broadcaster();

    m_server->moveToThread(m_serverThread);
    m_processor->moveToThread(m_processorThread);
    m_broadcaster->moveToThread(m_broadcasterThread);

    // Связываем сигналы между компонентами
    // Server::newConnection -> DataProcessor::processIncomingData
   // connect(m_server, &Server::newConnection, m_processor, &DataProcessor::processIncomingData, Qt::QueuedConnection);
    // DataProcessor::packetSaved -> Broadcaster (обновление ID не требуется отдельно, используем maxId)
    // Broadcaster::broadcastData -> Server::broadcastNow
    connect(m_broadcaster, &Broadcaster::broadcastData, m_server, &Server::broadcastNow, Qt::QueuedConnection);

    // Для GUI логи
    connect(m_processor, &DataProcessor::logMessage, this, &MainWindowServer::appendLog, Qt::QueuedConnection);
    connect(m_broadcaster, &Broadcaster::logMessage, this, &MainWindowServer::appendLog, Qt::QueuedConnection);
    connect(m_server, &Server::clientConnected, this, &MainWindowServer::onClientEvent, Qt::QueuedConnection);
    connect(m_server, &Server::clientDisconnected, this, &MainWindowServer::onClientEvent, Qt::QueuedConnection);

    // Запуск потоков
    m_serverThread->start();
    m_processorThread->start();
    m_broadcasterThread->start();
}

void MainWindowServer::startServerInThread()
{
    createThreads();

    // Запускаем сервер в его потоке
    bool ok = false;
    //QMetaObject::invokeMethod(m_server, "start", Qt::BlockingQueuedConnection, &ok);
    if (!ok) {
        appendLog("Ошибка запуска сервера");
        stopServer();
        return;
    }
    // Запуск таймера широковещания
    QMetaObject::invokeMethod(m_broadcaster, "start", Qt::QueuedConnection,
                              Q_ARG(int, BROADCAST_INTERVAL_MS));
    m_startStopBtn->setText("Остановить сервер");
    m_statusLabel->setText("Запущен");
    appendLog("Сервер запущен");
}

void MainWindowServer::stopServer()
{
    if (m_serverThread) {
        // Остановка сервера
        QMetaObject::invokeMethod(m_server, "stop", Qt::BlockingQueuedConnection);
        // Остановка потоков
        m_serverThread->quit();
        m_serverThread->wait(3000);
        m_processorThread->quit();
        m_processorThread->wait(3000);
        m_broadcasterThread->quit();
        m_broadcasterThread->wait(3000);
        // Удаление объектов
        delete m_serverThread; m_serverThread = nullptr;
        delete m_processorThread; m_processorThread = nullptr;
        delete m_broadcasterThread; m_broadcasterThread = nullptr;
        // Объекты удалятся вместе с потоками (были перемещены)
        m_server = nullptr;
        m_processor = nullptr;
        m_broadcaster = nullptr;
    }
    m_startStopBtn->setText("Запустить сервер");
    m_statusLabel->setText("Остановлен");
    m_clientList->clear();
    appendLog("Сервер остановлен");
}

void MainWindowServer::appendLog(const QString &text)
{
    m_logText->append(text);
}

void MainWindowServer::onClientEvent(const QString &text)
{
    if (text.startsWith("Connected")) {
        m_clientList->addItem(text);
    } else if (text.startsWith("Disconnected")) {
        // удаляем соответствующий элемент
        for (int i = 0; i < m_clientList->count(); ++i) {
            if (m_clientList->item(i)->text() == text) {
                delete m_clientList->takeItem(i);
                break;
            }
        }
    }
}