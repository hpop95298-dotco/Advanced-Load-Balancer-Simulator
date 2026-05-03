#pragma once

#include <QObject>
#include <QString>
#include <QQueue>
#include <atomic>
#include <memory>
#include "../Core/Request.h"

namespace Network {

enum class ServerStatus {
    Online,
    Offline,
    Overloaded
};

/**
 * @brief Represents a virtual server node in the cluster.
 * Handles request processing asynchronously.
 */
class VirtualServer : public QObject {
    Q_OBJECT

public:
    explicit VirtualServer(QString id, int capacity, double weight, QObject* parent = nullptr);
    virtual ~VirtualServer() = default;

    // Getters
    QString id() const { return m_id; }
    int capacity() const { return m_capacity; }
    double weight() const { return m_weight; }
    int activeConnections() const { return m_activeConnections; }
    double cpuLoad() const { return m_cpuLoad; }
    ServerStatus status() const { return m_status; }

    // Control
    void processRequest(const Core::Request& request);
    void setStatus(ServerStatus status);
    void kill(); // Simulates a crash

signals:
    void loadChanged(QString serverId, double cpuLoad, int activeConnections);
    void statusChanged(QString serverId, ServerStatus status);
    void requestFinished(QString serverId, QString clientIp);

protected:
    QString m_id;
    int m_capacity;
    double m_weight;
    std::atomic<int> m_activeConnections{0};
    std::atomic<double> m_cpuLoad{0.0};
    ServerStatus m_status{ServerStatus::Online};

    virtual void simulateWork(int ms);
};

} // namespace Network
