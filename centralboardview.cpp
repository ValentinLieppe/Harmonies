#include "centralboardview.h"
#include <QGraphicsEllipseItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsSceneMouseEvent>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <cmath>

class ClickableEllipse : public QGraphicsEllipseItem {
public:
    int index;
    CentralBoardView* view;
    ClickableEllipse(qreal x, qreal y, qreal w, qreal h, int idx, CentralBoardView* v) 
        : QGraphicsEllipseItem(x, y, w, h), index(idx), view(v) {
        setAcceptHoverEvents(true);
        setPen(Qt::NoPen);
        setBrush(Qt::transparent);
    }
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override {
        Q_UNUSED(event);
        emit view->groupClicked(index);
    }
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override {
        Q_UNUSED(event);
        setBrush(QBrush(QColor(251, 192, 45, 80))); // Semi-transparent yellow
    }
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override {
        Q_UNUSED(event);
        setBrush(Qt::transparent);
    }
};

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

CentralBoardView::CentralBoardView(QWidget* parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(this);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setBackgroundBrush(Qt::transparent);
    setAttribute(Qt::WA_StyledBackground, true);
    setAutoFillBackground(false);
    setFrameShape(QFrame::NoFrame);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    
    // Set a fixed scene size matching the image (700x710)
    scene->setSceneRect(0, 0, 700, 710);
    setFixedSize(400, 400); 
}

void CentralBoardView::setPlateauCentral(const PlateauCentral& plateau) {
    scene->clear();
    
    // Load and draw background image
    QString imgPath = QCoreApplication::applicationDirPath() + "/Images/centralBoard.png";
    if (!QFile::exists(imgPath)) imgPath = QDir::currentPath() + "/Images/centralBoard.png";
    if (!QFile::exists(imgPath)) imgPath = "Images/centralBoard.png";

    QPixmap pixmap(imgPath);
    if (!pixmap.isNull()) {
        QGraphicsPixmapItem* bg = scene->addPixmap(pixmap);
        bg->setZValue(-1);
    }

    const auto& groupes = plateau.getGroupesJetons();
    
    // Calculated center and radius for the 700x710 image
    qreal centerX = 350.0;
    qreal centerY = 355.0;
    qreal starRadius = 230.0;
    
    for (size_t i = 0; i < groupes.size(); ++i) {
        // Adjust angle to match the image circles (approximate pentagon)
        double angle = -M_PI / 2.0 + (i * 2.0 * M_PI / 5.0); 
        qreal gx = centerX + starRadius * cos(angle);
        qreal gy = centerY + starRadius * sin(angle);
        
        // Slot size matches the circles
        qreal slotSize = 140.0;
        ClickableEllipse* slot = new ClickableEllipse(gx - slotSize/2.0, gy - slotSize/2.0, slotSize, slotSize, i, this);
        scene->addItem(slot);
        
        drawGroup(groupes[i], gx, gy);
    }
    
    fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

void CentralBoardView::resizeEvent(QResizeEvent* event) {
    QGraphicsView::resizeEvent(event);
    fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

void CentralBoardView::drawGroup(const GroupeJetons& groupe, qreal x, qreal y) {
    const auto& jetons = groupe.getJetons();
    qreal tokenRadius = 35.0; // Larger tokens for the 700px scene
    qreal offset = 42.0;
    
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
            QPen(QColor(0,0,0, 150), 2),
            QBrush(getJetonColor(jetons[i].getCouleur()))
        );
        
        // Add a subtle highlight/reflection effect
        QGraphicsEllipseItem* shine = scene->addEllipse(
            x + positions[i].x() - tokenRadius * 0.6,
            y + positions[i].y() - tokenRadius * 0.8,
            tokenRadius * 0.5,
            tokenRadius * 0.3,
            Qt::NoPen,
            QBrush(QColor(255, 255, 255, 60))
        );
    }
}
