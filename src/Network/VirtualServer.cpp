#include "VirtualServer.h"
#include <QtConcurrent>
#include <QThread>
#include <QRandomGenerator>

namespace Network {

VirtualServer::VirtualServer(QString id, int capacity, double weight, QObject* parent)
    : QObject(parent), m_id(std::move(id)), m_capacity(capacity), m_weight(weight) {}

void VirtualServer::processRequest(const Core::Request& request) {
    if (m_status == ServerStatus::Offline) return;

    m_activeConnections++;
    
    // Simulate CPU load increase
    double loadInc = (1.0 / m_capacity) * 100.0;
    m_cpuLoad = std::min(100.0, m_cpuLoad.load() + loadInc);

    emit loadChanged(m_id, m_cpuLoad, m_activeConnections);

    // Run processing in thread pool
    (void)QtConcurrent::run([this, complexity = request.complexity, clientIp = QString::fromStdString(request.clientIp)] {
        simulateWork(complexity);
        
        m_activeConnections--;
        // Simulate CPU load decrease (gradual)
        double loadDec = (1.0 / m_capacity) * 100.0;
        m_cpuLoad = std::max(0.0, m_cpuLoad.load() - loadDec);

        emit loadChanged(m_id, m_cpuLoad, m_activeConnections);
        emit requestFinished(m_id, clientIp);
    });
}

void VirtualServer::simulateWork(int ms) {
    // Add some jitter
    int jitter = QRandomGenerator::global()->bounded(-10, 11);
    QThread::msleep(std::max(1, ms + jitter));
}

void VirtualServer::setStatus(ServerStatus status) {
    if (m_status != status) {
        m_status = status;
        emit statusChanged(m_id, m_status);
    }
}

void VirtualServer::kill() {
    setStatus(ServerStatus::Offline);
    m_activeConnections = 0;
    m_cpuLoad = 0.0;
    emit loadChanged(m_id, 0.0, 0);
}

} // namespace Network
