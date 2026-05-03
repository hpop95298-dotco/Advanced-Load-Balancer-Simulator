#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QMap>

namespace UI {

class ServerNodeItem : public QGraphicsEllipseItem {
public:
    ServerNodeItem(QString id, QGraphicsItem* parent = nullptr);
    void updateStatus(bool online);
    QString id() const { return m_id; }

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;

private:
    QString m_id;
    bool m_isOnline{true};
};

class NetworkTopologyView : public QGraphicsView {
    Q_OBJECT

public:
    explicit NetworkTopologyView(QWidget* parent = nullptr);

    void addServerNode(QString id, QPointF pos);
    void updateServerStatus(QString id, bool online);
    void showTrafficPulse(QString serverId);

signals:
    void serverKilled(QString id);

private:
    QGraphicsScene* m_scene;
    QMap<QString, ServerNodeItem*> m_nodes;
    QGraphicsRectItem* m_balancerItem;
};

} // namespace UI
