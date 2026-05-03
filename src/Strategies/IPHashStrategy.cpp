#include "ConcreteStrategies.h"
#include "../Network/VirtualServer.h"
#include "../Core/Request.h"
#include <functional>

namespace Strategies {

std::shared_ptr<Network::VirtualServer> IPHashStrategy::selectServer(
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

    // Use std::hash for the client IP
    std::size_t hashValue = std::hash<std::string>{}(request.clientIp);
    size_t index = hashValue % onlineServers.size();
    
    return onlineServers[index];
}

} // namespace Strategies
