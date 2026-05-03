#pragma once

#include <QObject>
#include <QStringList>
#include <QMutex>
#include <memory>

namespace Core {

/**
 * @brief Singleton for system-wide health monitoring and logging.
 */
class SystemMonitor : public QObject {
    Q_OBJECT

public:
    static SystemMonitor& instance() {
        static SystemMonitor instance;
        return instance;
    }

    void log(const QString& message);
    QStringList logs() const;

signals:
    void newLogEntry(QString message);

private:
    explicit SystemMonitor(QObject* parent = nullptr) : QObject(parent) {}
    ~SystemMonitor() override = default;
    
    SystemMonitor(const SystemMonitor&) = delete;
    SystemMonitor& operator=(const SystemMonitor&) = delete;

    QStringList m_logs;
    mutable QMutex m_mutex;
};

} // namespace Core
