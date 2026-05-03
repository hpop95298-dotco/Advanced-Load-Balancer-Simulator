#include "SystemMonitor.h"
#include <QDateTime>

namespace Core {

void SystemMonitor::log(const QString& message) {
    QMutexLocker locker(&m_mutex);
    QString timestamped = QString("[%1] %2")
                          .arg(QDateTime::currentDateTime().toString("HH:mm:ss.zzz"))
                          .arg(message);
    m_logs.append(timestamped);
    
    // Keep logs manageable
    if (m_logs.size() > 1000) {
        m_logs.removeFirst();
    }

    emit newLogEntry(timestamped);
}

QStringList SystemMonitor::logs() const {
    QMutexLocker locker(&m_mutex);
    return m_logs;
}

} // namespace Core
