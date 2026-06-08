#include "boardview.h"
#include "hexcell.h"

BoardView::BoardView(QWidget* parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(this);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}

void BoardView::setPlateau(const PlateauPersonnel& plateau) {
    scene->clear();
    for (auto const& [hex, c] : plateau.getCases()) {
        int ql = hex.getQ();
        int rl = hex.getR();
        int sl = hex.getS();
        
        // No rotation of coordinates needed now, the 30deg shift is handled by flat-topping
        HexCell* cell = new HexCell(ql, rl, sl, ql, rl, sl, cellSize);
        connect(cell, &HexCell::clicked, this, &BoardView::cellClicked);
        
        cell->setTokens(c.getPileJetons());
        cell->setHasCube(c.contientCube());
        
        scene->addItem(cell);
    }
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-cellSize, -cellSize, cellSize, cellSize));
}
