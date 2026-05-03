#pragma once

#include <QObject>
#include <QVector>
#include <QMap>
#include <memory>
#include <vector>
#include "../Strategies/IBalancingStrategy.h"
#include "../Network/VirtualServer.h"

namespace Core {

/**
 * @brief The main Load Balancer logic.
 * Decouples strategy and server management from the UI.
 */
class LoadBalancer : public QObject {
    Q_OBJECT

public:
    explicit LoadBalancer(QObject* parent = nullptr);

    void setStrategy(std::unique_ptr<Strategies::IBalancingStrategy> strategy);
    void addServer(std::shared_ptr<Network::VirtualServer> server);
    void removeServer(const QString& serverId);

    /**
     * @brief Entry point for incoming traffic.
     */
    void handleIncomingRequest(const Request& request);

signals:
    void requestRouted(QString serverId, QString clientIp);
    void noServerAvailable(const Request& request);

private:
    std::unique_ptr<Strategies::IBalancingStrategy> m_strategy;
    std::vector<std::shared_ptr<Network::VirtualServer>> m_servers;
};

} // namespace Core
