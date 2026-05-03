#include "ConcreteStrategies.h"
#include "../Network/VirtualServer.h"
#include <algorithm>

namespace Strategies {

std::shared_ptr<Network::VirtualServer> WeightedLeastConnectionStrategy::selectServer(
    const std::vector<std::shared_ptr<Network::VirtualServer>>& servers,
    const Core::Request& request) {
    
    if (servers.empty()) return nullptr;

    std::shared_ptr<Network::VirtualServer> bestServer = nullptr;
    double minLoad = std::numeric_limits<double>::max();

    for (const auto& server : servers) {
        if (server->status() == Network::ServerStatus::Offline) continue;

        // Formula: Load = ActiveConnections / Weight
        // We add a small epsilon to avoid division by zero if weight is 0
        double currentLoad = static_cast<double>(server->activeConnections()) / (server->weight() + 0.001);
        
        if (currentLoad < minLoad) {
            minLoad = currentLoad;
            bestServer = server;
        }
    }

    return bestServer;
}

} // namespace Strategies
