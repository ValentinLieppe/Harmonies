#ifndef CENTRALBOARDVIEW_H
#define CENTRALBOARDVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include "plateau_central.h"

class CentralBoardView : public QGraphicsView {
    Q_OBJECT
public:
    CentralBoardView(QWidget* parent = nullptr);
    void setPlateauCentral(const PlateauCentral& plateau);

protected:
    void resizeEvent(QResizeEvent* event) override;

signals:
    void groupClicked(int index);

private:
    QGraphicsScene* scene;
    void drawGroup(const GroupeJetons& groupe, qreal x, qreal y);
};

#endif // CENTRALBOARDVIEW_H
