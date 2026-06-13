#include "boardview.h"
#include "hexcell.h"

BoardView::BoardView(QWidget* parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(this);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setBackgroundBrush(QColor(18, 18, 18));
    setFrameShape(QFrame::NoFrame);
    setInteractive(true);
}

void BoardView::setPlateau(const PlateauPersonnel& plateau, bool isCurrentPlayer) {
    scene->clear();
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
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-cellSize, -cellSize, cellSize, cellSize));
}
