#include "LoadBalancer.h"
#include "SystemMonitor.h"
#include <algorithm>

namespace Core {

LoadBalancer::LoadBalancer(QObject* parent) : QObject(parent) {}

void LoadBalancer::setStrategy(std::unique_ptr<Strategies::IBalancingStrategy> strategy) {
    m_strategy = std::move(strategy);
    SystemMonitor::instance().log(QString("Strategy changed to: %1")
                                  .arg(QString::fromStdString(m_strategy->getName())));
}

void LoadBalancer::addServer(std::shared_ptr<Network::VirtualServer> server) {
    m_servers.push_back(server);
    SystemMonitor::instance().log(QString("Server added: %1").arg(server->id()));
}

void LoadBalancer::removeServer(const QString& serverId) {
    auto it = std::remove_if(m_servers.begin(), m_servers.end(),
                             [&](const auto& s) { return s->id() == serverId; });
    if (it != m_servers.end()) {
        m_servers.erase(it, m_servers.end());
        SystemMonitor::instance().log(QString("Server removed: %1").arg(serverId));
    }
}

void LoadBalancer::handleIncomingRequest(const Request& request) {
    if (!m_strategy) {
        SystemMonitor::instance().log("Error: No strategy set for Load Balancer!");
        emit noServerAvailable(request);
        return;
    }

    auto selectedServer = m_strategy->selectServer(m_servers, request);

    if (selectedServer) {
        selectedServer->processRequest(request);
        emit requestRouted(selectedServer->id(), QString::fromStdString(request.clientIp));
    } else {
        SystemMonitor::instance().log(QString("Traffic dropped: No available servers for IP %1")
                                      .arg(QString::fromStdString(request.clientIp)));
        emit noServerAvailable(request);
    }
}

} // namespace Core
