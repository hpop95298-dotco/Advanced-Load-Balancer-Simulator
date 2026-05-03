#include "NetworkTopologyView.h"
#include <QGraphicsSceneMouseEvent>
#include <QPen>
#include <QBrush>
#include <QPropertyAnimation>
#include <QGraphicsDropShadowEffect>
#include <QTimer>

namespace UI {

ServerNodeItem::ServerNodeItem(QString id, QGraphicsItem* parent)
    : QGraphicsEllipseItem(-25, -25, 50, 50, parent), m_id(id) {
    
    setBrush(QBrush(QColor("#2ecc71"))); // Green
    setPen(QPen(Qt::white, 2));
    setAcceptHoverEvents(true);
    setToolTip(QString("Server: %1\nClick to Kill").arg(id));

    auto shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0, 0, 0, 150));
    setGraphicsEffect(shadow);
}

void ServerNodeItem::updateStatus(bool online) {
    m_isOnline = online;
    setBrush(online ? QBrush(QColor("#2ecc71")) : QBrush(QColor("#e74c3c")));
}

void ServerNodeItem::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    if (m_isOnline) {
        auto view = dynamic_cast<NetworkTopologyView*>(scene()->views().first());
        if (view) emit view->serverKilled(m_id);
    }
    QGraphicsEllipseItem::mousePressEvent(event);
}

NetworkTopologyView::NetworkTopologyView(QWidget* parent)
    : QGraphicsView(parent), m_scene(new QGraphicsScene(this)) {
    
    setScene(m_scene);
    setRenderHint(QPainter::Antialiasing);
    setBackgroundBrush(QBrush(QColor("#1e1e1e"))); // Dark background

    // Draw Balancer in center
    m_balancerItem = m_scene->addRect(-40, -20, 80, 40, QPen(Qt::white, 2), QBrush(QColor("#3498db")));
    auto text = m_scene->addText("Load Balancer");
    text->setDefaultTextColor(Qt::white);
    text->setPos(-35, -15);

    // Legend
    auto onlineLegend = m_scene->addEllipse(350, -250, 15, 15, QPen(Qt::white), QBrush(QColor("#2ecc71")));
    auto onlineText = m_scene->addText("Online");
    onlineText->setDefaultTextColor(Qt::white);
    onlineText->setPos(370, -255);

    auto offlineLegend = m_scene->addEllipse(350, -220, 15, 15, QPen(Qt::white), QBrush(QColor("#e74c3c")));
    auto offlineText = m_scene->addText("Offline");
    offlineText->setDefaultTextColor(Qt::white);
    offlineText->setPos(370, -225);
}

void NetworkTopologyView::addServerNode(QString id, QPointF pos) {
    auto node = new ServerNodeItem(id);
    node->setPos(pos);
    m_scene->addItem(node);
    m_nodes[id] = node;

    // Draw connection line
    m_scene->addLine(0, 0, pos.x(), pos.y(), QPen(QColor(255, 255, 255, 100), 1, Qt::DashLine));
    
    auto label = m_scene->addText(id);
    label->setDefaultTextColor(Qt::white);
    label->setPos(pos.x() - 20, pos.y() + 25);
}

void NetworkTopologyView::updateServerStatus(QString id, bool online) {
    if (m_nodes.contains(id)) {
        m_nodes[id]->updateStatus(online);
    }
}

void NetworkTopologyView::showTrafficPulse(QString serverId) {
    if (!m_nodes.contains(serverId)) return;
    
    // Simple visual feedback for traffic
    auto pos = m_nodes[serverId]->pos();
    auto pulse = m_scene->addEllipse(pos.x()-5, pos.y()-5, 10, 10, QPen(Qt::white), QBrush(Qt::white));
    
    // In a full implementation, we'd use QPropertyAnimation here
    // For now, just a quick visual artifact
    QTimer::singleShot(200, [pulse, scene = m_scene] {
        scene->removeItem(pulse);
        delete pulse;
    });
}

} // namespace UI
