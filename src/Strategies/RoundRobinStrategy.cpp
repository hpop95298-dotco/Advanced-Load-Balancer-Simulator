#include "ConcreteStrategies.h"
#include "../Network/VirtualServer.h"
#include <algorithm>

namespace Strategies {

std::shared_ptr<Network::VirtualServer> RoundRobinStrategy::selectServer(
    const std::vector<std::shared_ptr<Network::VirtualServer>>& servers,
    const Core::Request& request) {
    
    if (servers.empty()) return nullptr;

    // Filter online servers
    std::vector<std::shared_ptr<Network::VirtualServer>> onlineServers;
    for (const auto& s : servers) {
        if (s->status() != Network::ServerStatus::Offline) {
            onlineServers.push_back(s);
        }
    }

    if (onlineServers.empty()) return nullptr;

    size_t index = m_currentIndex.fetch_add(1, std::memory_order_relaxed) % onlineServers.size();
    return onlineServers[index];
}

} // namespace Strategies
