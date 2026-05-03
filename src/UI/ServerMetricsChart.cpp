#include "ServerMetricsChart.h"
#include <QDateTime>

namespace UI {

ServerMetricsChart::ServerMetricsChart(QWidget* parent)
    : QChartView(parent), m_chart(new QChart()) {
    
    m_chart->setTitle("Real-Time Server Load (CPU %)");
    m_chart->setAnimationOptions(QChart::SeriesAnimations);
    m_chart->setTheme(QChart::ChartThemeDark);

    m_axisX = new QValueAxis();
    m_axisX->setTitleText("Time (s)");
    m_axisX->setRange(0, 60);

    m_axisY = new QValueAxis();
    m_axisY->setTitleText("Load %");
    m_axisY->setRange(0, 100);

    m_chart->addAxis(m_axisX, Qt::AlignBottom);
    m_chart->addAxis(m_axisY, Qt::AlignLeft);

    setChart(m_chart);
    setRenderHint(QPainter::Antialiasing);

    m_startTime = QDateTime::currentMSecsSinceEpoch();
}

void ServerMetricsChart::addServerSeries(QString id) {
    if (m_seriesMap.contains(id)) return;

    auto series = new QLineSeries();
    series->setName(id);
    m_chart->addSeries(series);
    series->attachAxis(m_axisX);
    series->attachAxis(m_axisY);
    m_seriesMap[id] = series;
}

void ServerMetricsChart::updateMetric(QString id, double value) {
    if (!m_seriesMap.contains(id)) return;

    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    double elapsedSeconds = (currentTime - m_startTime) / 1000.0;

    auto series = m_seriesMap[id];
    series->append(elapsedSeconds, value);

    // Dynamic scroll
    if (elapsedSeconds > m_axisX->max()) {
        m_axisX->setRange(elapsedSeconds - 60, elapsedSeconds);
    }

    // Keep memory clean
    if (series->count() > 500) {
        series->remove(0);
    }
}

} // namespace UI
