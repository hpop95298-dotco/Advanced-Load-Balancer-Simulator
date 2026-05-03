#pragma once

#include <string>
#include <chrono>

namespace Core {

/**
 * @brief Represents an incoming client request.
 */
struct Request {
    std::string clientIp;
    std::string payload;
    std::chrono::system_clock::time_point timestamp;
    int complexity; // Simulated processing cost (e.g., ms)

    Request(std::string ip, std::string data, int cost)
        : clientIp(std::move(ip)), payload(std::move(data)), 
          timestamp(std::chrono::system_clock::now()), complexity(cost) {}
};

} // namespace Core
