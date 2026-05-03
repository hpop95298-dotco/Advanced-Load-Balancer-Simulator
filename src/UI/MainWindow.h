#pragma once

#include <QMainWindow>
#include <QMap>
#include <memory>
#include "../Core/LoadBalancer.h"
#include "NetworkTopologyView.h"
#include "ServerMetricsChart.h"

QT_BEGIN_NAMESPACE
class QLabel;
class QTimer;
QT_END_NAMESPACE

namespace UI {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void onAddServerClicked();
    void onStrategyChanged(int index);
    void onSimulateTrafficClicked();
    void onServerKilled(QString serverId);

private:
    void createSampleServers();

    std::shared_ptr<Core::LoadBalancer> m_loadBalancer;
    QMap<QString, std::shared_ptr<Network::VirtualServer>> m_serverMap;
    NetworkTopologyView* m_topologyView;
    ServerMetricsChart* m_metricsChart;
    QTimer* m_simulationTimer;
    QLabel* m_serverCountLabel;
    QLabel* m_activeConnLabel;
};

} // namespace UI
