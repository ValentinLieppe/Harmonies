#include "centralboardview.h"
#include <QGraphicsEllipseItem>
#include <QGraphicsSceneMouseEvent>
#include <cmath>

class ClickableEllipse : public QGraphicsEllipseItem {
public:
    int index;
    CentralBoardView* view;
    ClickableEllipse(qreal x, qreal y, qreal w, qreal h, int idx, CentralBoardView* v) 
        : QGraphicsEllipseItem(x, y, w, h), index(idx), view(v) {
        setAcceptHoverEvents(true);
    }
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override {
        emit view->groupClicked(index);
    }
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override {
        setBrush(QBrush(QColor(200, 200, 200, 100)));
    }
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override {
        setBrush(Qt::NoBrush);
    }
};

CentralBoardView::CentralBoardView(QWidget* parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(this);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setBackgroundBrush(Qt::transparent);
    setFrameShape(QFrame::NoFrame);
    setMinimumSize(300, 300);
}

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

void CentralBoardView::drawGroup(const GroupeJetons& groupe, qreal x, qreal y) {
    const auto& jetons = groupe.getJetons();
    qreal tokenRadius = 10.0;
    qreal offset = 12.0;
    
    // Positions in a triangle
    QPointF positions[3] = {
        QPointF(0, -offset),
        QPointF(-offset * 0.866, offset * 0.5),
        QPointF(offset * 0.866, offset * 0.5)
    };
    
    for (size_t i = 0; i < jetons.size() && i < 3; ++i) {
        QGraphicsEllipseItem* ellipse = scene->addEllipse(
            x + positions[i].x() - tokenRadius,
            y + positions[i].y() - tokenRadius,
            tokenRadius * 2,
            tokenRadius * 2,
            QPen(Qt::black, 1),
            QBrush(getJetonColor(jetons[i].getCouleur()))
        );
        ellipse->setToolTip(QString::fromStdString(jetons[i].getInitiale()));
    }
}

void CentralBoardView::setPlateauCentral(const PlateauCentral& plateau) {
    scene->clear();
    const auto& groupes = plateau.getGroupesJetons();
    qreal starRadius = 80.0;
    
    for (size_t i = 0; i < groupes.size(); ++i) {
        double angle = -M_PI / 2.0 + (i * 2.0 * M_PI / 5.0); // Start from top
        qreal gx = starRadius * cos(angle);
        qreal gy = starRadius * sin(angle);
        
        // Draw a clickable area for the group
        ClickableEllipse* slot = new ClickableEllipse(gx - 30, gy - 30, 60, 60, i, this);
        slot->setPen(QPen(Qt::lightGray, 1, Qt::DashLine));
        scene->addItem(slot);
        
        drawGroup(groupes[i], gx, gy);
    }
    
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
}
