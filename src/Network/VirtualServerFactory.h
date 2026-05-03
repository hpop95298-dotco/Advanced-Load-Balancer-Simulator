#pragma once

#include "VirtualServer.h"
#include <memory>
#include <QString>

namespace Network {

enum class ServerType {
    Standard,
    HighPerformance,
    Eco
};

/**
 * @brief Factory Pattern to instantiate different types of servers.
 */
class VirtualServerFactory {
public:
    static std::shared_ptr<VirtualServer> createServer(ServerType type, QString id);
};

} // namespace Network
