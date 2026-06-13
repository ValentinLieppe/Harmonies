#include "hexcell.h"
#include <cmath>
#include <QGraphicsSceneHoverEvent>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsEllipseItem>
#include <QGraphicsRectItem>
#include <QDebug>

static QColor getJetonColor(Couleur c) {
    switch(c) {
        case Couleur::Gris: return Qt::gray;
        case Couleur::Bleu: return QColor(0, 191, 255);
        case Couleur::Marron: return QColor(139, 69, 19);
        case Couleur::Vert: return QColor(34, 139, 34);
        case Couleur::Jaune: return Qt::yellow;
        case Couleur::Rouge: return Qt::red;
        default: return Qt::black;
    }
}

HexCell::HexCell(int ql, int rl, int sl, int qv, int rv, int sv, qreal size, QGraphicsItem* parent)
    : QObject(), QGraphicsPolygonItem(parent), q_logic(ql), r_logic(rl), s_logic(sl), size(size) {
    
    QPolygonF polygon;
    for (int i = 0; i < 6; ++i) {
        double angle_deg = 60 * i;
        double angle_rad = M_PI / 180 * angle_deg;
        polygon << QPointF(size * cos(angle_rad), size * sin(angle_rad));
    }
    setPolygon(polygon);

    // Flat-topped axial to pixel
    qreal x = size * 3.0/2.0 * qv;
    qreal y = size * sqrt(3) * (rv + qv / 2.0);
    setPos(x, y);

    defaultBrush = QBrush(QColor(45, 45, 45)); // Dark hex background
    hoverBrush = QBrush(QColor(70, 70, 70));
    
    setBrush(defaultBrush);
    setPen(QPen(QColor(80, 80, 80), 1)); // Default gray border
    setAcceptHoverEvents(true);
}

void HexCell::updateHighlight(bool isCurrentPlayer) {
    if (isCurrentPlayer) {
        setPen(QPen(QColor(251, 192, 45, 180), 1.5)); // Yellowish highlight for active player
    } else {
        setPen(QPen(QColor(80, 80, 80), 1)); // Gray for inactive
    }
}

void HexCell::setTokens(const std::vector<Jeton>& jetons) {
    for (QGraphicsItem* child : childItems()) { delete child; }

    qreal tokenRadius = size * 0.4;
    for (size_t i = 0; i < jetons.size(); ++i) {
        qreal offset = i * 3.0;
        QGraphicsEllipseItem* ellipse = new QGraphicsEllipseItem(
            -tokenRadius - offset, -tokenRadius - offset, 
            tokenRadius * 2, tokenRadius * 2, this);
        
        ellipse->setBrush(getJetonColor(jetons[i].getCouleur()));
        ellipse->setPen(QPen(Qt::black, 0.5));
        ellipse->setZValue(i + 1);
    }
}

void HexCell::setHasCube(bool hasCube) {
    if (hasCube) {
        qreal cubeSize = size * 0.5;
        QGraphicsRectItem* rect = new QGraphicsRectItem(
            -cubeSize/2, -cubeSize/2, cubeSize, cubeSize, this);
        rect->setBrush(QBrush(QColor(255, 140, 0))); // Dark Orange
        rect->setPen(QPen(Qt::black, 1));
        rect->setZValue(100); // Always on top
    }
}

void HexCell::hoverEnterEvent(QGraphicsSceneHoverEvent* event) {
    setBrush(hoverBrush);
    QGraphicsPolygonItem::hoverEnterEvent(event);
}

void HexCell::hoverLeaveEvent(QGraphicsSceneHoverEvent* event) {
    setBrush(defaultBrush);
    QGraphicsPolygonItem::hoverLeaveEvent(event);
}

void HexCell::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    emit clicked(q_logic, r_logic, s_logic);
    QGraphicsPolygonItem::mousePressEvent(event);
}
