#include "VirtualServerFactory.h"

namespace Network {

std::shared_ptr<VirtualServer> VirtualServerFactory::createServer(ServerType type, QString id) {
    switch (type) {
        case ServerType::HighPerformance:
            // High capacity, high weight
            return std::make_shared<VirtualServer>(id, 500, 2.0);
        case ServerType::Eco:
            // Low capacity, low weight
            return std::make_shared<VirtualServer>(id, 50, 0.5);
        case ServerType::Standard:
        default:
            return std::make_shared<VirtualServer>(id, 100, 1.0);
    }
}

} // namespace Network
