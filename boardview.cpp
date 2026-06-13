#include "boardview.h"
#include "hexcell.h"
#include <QGraphicsPixmapItem>
#include <QCoreApplication>
#include <QDir>
#include <QFile>

BoardView::BoardView(QWidget* parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(this);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setBackgroundBrush(Qt::transparent);
    setFrameShape(QFrame::NoFrame);
    setInteractive(true);
}

void BoardView::setPlateau(const PlateauPersonnel& plateau, bool isCurrentPlayer, char face) {
    scene->clear();

    // Load Background Image
    QString fileName = (face == 'B') ? "boardB.png" : "boardA.png";
    QString imgPath = QCoreApplication::applicationDirPath() + "/Images/" + fileName;
    if (!QFile::exists(imgPath)) imgPath = QDir::currentPath() + "/Images/" + fileName;
    if (!QFile::exists(imgPath)) imgPath = "Images/" + fileName;

    QPixmap pixmap(imgPath);
    if (!pixmap.isNull()) {
        QGraphicsPixmapItem* bg = scene->addPixmap(pixmap);
        // Center the pixmap
        bg->setPos(-pixmap.width()/2.0, -pixmap.height()/2.0);
        bg->setZValue(-1);
    }

    for (auto const& [hex, c] : plateau.getCases()) {
        int ql = hex.getQ();
        int rl = hex.getR();
        int sl = hex.getS();
        
        HexCell* cell = new HexCell(ql, rl, sl, ql, rl, sl, cellSize);
        connect(cell, &HexCell::clicked, this, &BoardView::cellClicked);
        
        cell->setTokens(c.getPileJetons());
        cell->setHasCube(c.contientCube());
        cell->updateHighlight(isCurrentPlayer);
        
        scene->addItem(cell);
    }
    scene->setSceneRect(-130, -130, 260, 260);

}
