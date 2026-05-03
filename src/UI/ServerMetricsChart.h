#pragma once

#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QtCharts/QValueAxis>
#include <QMap>
#include <QTimer>

namespace UI {

/**
 * @brief Real-time metrics visualization using Qt Charts.
 */
class ServerMetricsChart : public QChartView {
    Q_OBJECT

public:
    explicit ServerMetricsChart(QWidget* parent = nullptr);

    void addServerSeries(QString id);
    void updateMetric(QString id, double value);

private:
    QChart* m_chart;
    QMap<QString, QLineSeries*> m_seriesMap;
    QValueAxis* m_axisX;
    QValueAxis* m_axisY;
    qint64 m_startTime;
};

} // namespace UI
