#ifndef HEXCELL_H
#define HEXCELL_H

#include <QObject>
#include <QGraphicsPolygonItem>
#include <QBrush>
#include <QPen>
#include "hex.h"
#include "jeton.h"

class HexCell : public QObject, public QGraphicsPolygonItem {
    Q_OBJECT
public:
    HexCell(int q_logic, int r_logic, int s_logic, 
            int q_visual, int r_visual, int s_visual,
            qreal size, QGraphicsItem* parent = nullptr);

    int getQ() const { return q_logic; }
    int getR() const { return r_logic; }
    int getS() const { return s_logic; }

signals:
    void clicked(int q, int r, int s);

public:
    void setTokens(const std::vector<Jeton>& jetons);
    void setHasCube(bool hasCube);
    void updateHighlight(bool isCurrentPlayer);

protected:
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;

private:
    int q_logic, r_logic, s_logic;
    qreal size;
    QBrush defaultBrush;
    QBrush hoverBrush;
};

#endif // HEXCELL_H
