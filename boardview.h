#ifndef BOARDVIEW_H
#define BOARDVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include "plateau_personnel.h"

class BoardView : public QGraphicsView {
    Q_OBJECT
public:
    BoardView(QWidget* parent = nullptr);
    void setPlateau(const PlateauPersonnel& plateau);

signals:
    void cellClicked(int q, int r, int s);

private:
    QGraphicsScene* scene;
    qreal cellSize = 20.0;
};

#endif // BOARDVIEW_H
