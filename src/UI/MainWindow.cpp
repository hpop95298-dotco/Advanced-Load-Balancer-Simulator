#include "MainWindow.h"
#include "../Core/SystemMonitor.h"
#include "../Strategies/ConcreteStrategies.h"
#include "../Network/VirtualServerFactory.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <QTextEdit>
#include <QSplitter>
#include <QGroupBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QTimer>
#include <QRandomGenerator>
#include <QFile>

namespace UI {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), m_loadBalancer(std::make_shared<Core::LoadBalancer>()), 
      m_simulationTimer(new QTimer(this)) {
    
    setWindowTitle("Antigravity: Distributed Load Balancer Simulator");
    resize(1200, 800);

    // Main layout
    auto centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    auto mainLayout = new QVBoxLayout(centralWidget);

    // Top Control Bar
    auto controlBar = new QHBoxLayout();
    auto strategyLabel = new QLabel("Strategy:");
    auto strategyCombo = new QComboBox();
    strategyCombo->addItem("Round Robin");
    strategyCombo->addItem("Weighted Least Connection");
    strategyCombo->addItem("IP Hash");
    
    auto simulateBtn = new QPushButton("🚀 Start Simulation");
    simulateBtn->setObjectName("simulateBtn");
    auto addServerBtn = new QPushButton("➕ Add Server");
    
    // Load stylesheet
    QFile file(":/styles.qss");
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(file.readAll());
        this->setStyleSheet(styleSheet);
    }
    
    controlBar->addWidget(strategyLabel);
    controlBar->addWidget(strategyCombo);
    controlBar->addStretch();
    controlBar->addWidget(addServerBtn);
    controlBar->addWidget(simulateBtn);
    mainLayout->addLayout(controlBar);

    // Splitter for Topology and Charts
    auto mainSplitter = new QSplitter(Qt::Vertical);
    
    auto topSplitter = new QSplitter(Qt::Horizontal);
    m_topologyView = new NetworkTopologyView();
    topSplitter->addWidget(m_topologyView);
    
    auto sidePanel = new QWidget();
    auto sideLayout = new QVBoxLayout(sidePanel);
    
    auto statsGroupBox = new QGroupBox("System Stats");
    auto statsLayout = new QFormLayout();
    m_serverCountLabel = new QLabel("0");
    m_activeConnLabel = new QLabel("0");
    statsLayout->addRow("Servers:", m_serverCountLabel);
    statsLayout->addRow("Active Connections:", m_activeConnLabel);
    statsGroupBox->setLayout(statsLayout);
    sideLayout->addWidget(statsGroupBox);

    auto logLabel = new QLabel("System Logs");
    auto logsText = new QTextEdit();
    logsText->setReadOnly(true);
    sideLayout->addWidget(logLabel);
    sideLayout->addWidget(logsText);

    auto clearLogsBtn = new QPushButton("Clear Logs");
    sideLayout->addWidget(clearLogsBtn);
    connect(clearLogsBtn, &QPushButton::clicked, logsText, &QTextEdit::clear);

    topSplitter->addWidget(sidePanel);
    
    mainSplitter->addWidget(topSplitter);
    
    m_metricsChart = new ServerMetricsChart();
    mainSplitter->addWidget(m_metricsChart);
    
    mainLayout->addWidget(mainSplitter);

    // Initialize logic
    m_loadBalancer->setStrategy(std::make_unique<Strategies::RoundRobinStrategy>());
    createSampleServers();

    // Connections
    connect(strategyCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onStrategyChanged);
    connect(simulateBtn, &QPushButton::clicked, this, &MainWindow::onSimulateTrafficClicked);
    connect(addServerBtn, &QPushButton::clicked, this, &MainWindow::onAddServerClicked);
    connect(m_topologyView, &NetworkTopologyView::serverKilled, this, &MainWindow::onServerKilled);
    
    connect(m_loadBalancer.get(), &Core::LoadBalancer::requestRouted, this, [this](QString serverId) {
        m_topologyView->showTrafficPulse(serverId);
        
        // Count total active connections across all servers
        int total = 0;
        for(auto s : m_serverMap) total += s->activeConnections();
        m_activeConnLabel->setText(QString::number(total));
    });

    connect(&Core::SystemMonitor::instance(), &Core::SystemMonitor::newLogEntry, [logsText](QString msg) {
        logsText->append(msg);
    });
}

MainWindow::~MainWindow() = default;

void MainWindow::createSampleServers() {
    struct Config { QString id; Network::ServerType type; QPointF pos; };
    QVector<Config> configs = {
        {"Server-A", Network::ServerType::HighPerformance, QPointF(-200, -150)},
        {"Server-B", Network::ServerType::Standard, QPointF(200, -150)},
        {"Server-C", Network::ServerType::Standard, QPointF(-200, 150)},
        {"Server-D", Network::ServerType::Eco, QPointF(200, 150)}
    };

    for (const auto& cfg : configs) {
        auto server = Network::VirtualServerFactory::createServer(cfg.type, cfg.id);
        m_loadBalancer->addServer(server);
        m_serverMap[cfg.id] = server;
        m_topologyView->addServerNode(cfg.id, cfg.pos);
        m_metricsChart->addServerSeries(cfg.id);

        connect(server.get(), &Network::VirtualServer::loadChanged, [this](QString id, double load) {
            m_metricsChart->updateMetric(id, load);
        });

        connect(server.get(), &Network::VirtualServer::statusChanged, [this](QString id, Network::ServerStatus status) {
            m_topologyView->updateServerStatus(id, status == Network::ServerStatus::Online);
        });
    }
    m_serverCountLabel->setText(QString::number(m_serverMap.size()));
}

void MainWindow::onAddServerClicked() {
    QString id = QString("Server-%1").arg(QRandomGenerator::global()->bounded(1000, 9999));
    auto server = Network::VirtualServerFactory::createServer(Network::ServerType::Standard, id);
    m_loadBalancer->addServer(server);
    m_serverMap[id] = server;
    
    // Random position
    qreal x = QRandomGenerator::global()->bounded(-300, 301);
    qreal y = QRandomGenerator::global()->bounded(-250, 251);
    
    m_topologyView->addServerNode(id, QPointF(x, y));
    m_metricsChart->addServerSeries(id);

    connect(server.get(), &Network::VirtualServer::loadChanged, [this](QString id, double load) {
        m_metricsChart->updateMetric(id, load);
    });

    connect(server.get(), &Network::VirtualServer::statusChanged, [this](QString id, Network::ServerStatus status) {
        m_topologyView->updateServerStatus(id, status == Network::ServerStatus::Online);
    });

    m_serverCountLabel->setText(QString::number(m_serverMap.size()));
}

void MainWindow::onStrategyChanged(int index) {
    switch (index) {
        case 0: m_loadBalancer->setStrategy(std::make_unique<Strategies::RoundRobinStrategy>()); break;
        case 1: m_loadBalancer->setStrategy(std::make_unique<Strategies::WeightedLeastConnectionStrategy>()); break;
        case 2: m_loadBalancer->setStrategy(std::make_unique<Strategies::IPHashStrategy>()); break;
    }
}

void MainWindow::onSimulateTrafficClicked() {
    auto btn = qobject_cast<QPushButton*>(sender());
    if (m_simulationTimer->isActive()) {
        m_simulationTimer->stop();
        btn->setText("🚀 Start Simulation");
        btn->setStyleSheet("");
        Core::SystemMonitor::instance().log("Simulation stopped.");
    } else {
        m_simulationTimer->disconnect();
        connect(m_simulationTimer, &QTimer::timeout, [this] {
            QString ip = QString("192.168.1.%1").arg(QRandomGenerator::global()->bounded(1, 255));
            int cost = QRandomGenerator::global()->bounded(300, 1500);
            Core::Request req(ip.toStdString(), "GET /api/data", cost);
            m_loadBalancer->handleIncomingRequest(req);
        });
        m_simulationTimer->start(400); // 2.5 requests per second
        btn->setText("⏹ Stop Simulation");
        btn->setStyleSheet("background-color: #e74c3c;"); // Red stop button
        Core::SystemMonitor::instance().log("Simulation started.");
    }
}

void MainWindow::onServerKilled(QString serverId) {
    if (m_serverMap.contains(serverId)) {
        m_serverMap[serverId]->kill();
        Core::SystemMonitor::instance().log(QString("CRITICAL: Server %1 was killed manually!").arg(serverId));
    }
}

} // namespace UI
