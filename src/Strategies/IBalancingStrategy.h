#pragma once

#include <memory>
#include <vector>
#include <string>

namespace Network {
    class VirtualServer;
}

namespace Core {
    struct Request;
}

namespace Strategies {

/**
 * @brief Interface for load balancing strategies (Strategy Pattern)
 */
class IBalancingStrategy {
public:
    virtual ~IBalancingStrategy() = default;

    /**
     * @brief Selects a server from the list based on the implementation strategy.
     * @param servers List of available servers.
     * @param request The incoming request to be balanced.
     * @return std::shared_ptr<Network::VirtualServer> The selected server.
     */
    virtual std::shared_ptr<Network::VirtualServer> selectServer(
        const std::vector<std::shared_ptr<Network::VirtualServer>>& servers,
        const Core::Request& request) = 0;

    virtual std::string getName() const = 0;
};

} // namespace Strategies
