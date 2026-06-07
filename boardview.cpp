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
        HexCell* cell = new HexCell(hex.getQ(), hex.getR(), hex.getS(), cellSize);
        connect(cell, &HexCell::clicked, this, &BoardView::cellClicked);
        
        cell->setTokens(c.getPileJetons());
        cell->setHasCube(c.contientCube());
        
        scene->addItem(cell);
    }
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-cellSize, -cellSize, cellSize, cellSize));
}
