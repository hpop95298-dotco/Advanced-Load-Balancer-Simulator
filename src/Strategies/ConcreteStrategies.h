#pragma once

#include "IBalancingStrategy.h"
#include <atomic>

namespace Strategies {

class RoundRobinStrategy : public IBalancingStrategy {
public:
    std::shared_ptr<Network::VirtualServer> selectServer(
        const std::vector<std::shared_ptr<Network::VirtualServer>>& servers,
        const Core::Request& request) override;

    std::string getName() const override { return "Round Robin"; }

private:
    std::atomic<size_t> m_currentIndex{0};
};

class WeightedLeastConnectionStrategy : public IBalancingStrategy {
public:
    std::shared_ptr<Network::VirtualServer> selectServer(
        const std::vector<std::shared_ptr<Network::VirtualServer>>& servers,
        const Core::Request& request) override;

    std::string getName() const override { return "Weighted Least Connection"; }
};

class IPHashStrategy : public IBalancingStrategy {
public:
    std::shared_ptr<Network::VirtualServer> selectServer(
        const std::vector<std::shared_ptr<Network::VirtualServer>>& servers,
        const Core::Request& request) override;

    std::string getName() const override { return "IP Hash"; }
};

} // namespace Strategies
