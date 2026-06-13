#ifndef BOARDVIEW_H
#define BOARDVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include "plateau_personnel.h"

class BoardView : public QGraphicsView {
    Q_OBJECT
public:
    BoardView(QWidget* parent = nullptr);
    void setPlateau(const PlateauPersonnel& plateau, bool isCurrentPlayer = false, char face = 'A');

signals:
    void cellClicked(int q, int r, int s);

private:
    QGraphicsScene* scene;
    qreal cellSize = 17.5; // Slightly reduced to fit better
};

#endif // BOARDVIEW_H
