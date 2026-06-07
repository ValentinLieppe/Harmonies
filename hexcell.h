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
    HexCell(int q, int r, int s, qreal size, QGraphicsItem* parent = nullptr);

    int getQ() const { return q; }
    int getR() const { return r; }
    int getS() const { return s; }

signals:
    void clicked(int q, int r, int s);

public:
    void setTokens(const std::vector<Jeton>& jetons);
    void setHasCube(bool hasCube);

protected:
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;

private:
    int q, r, s;
    qreal size;
    QBrush defaultBrush;
    QBrush hoverBrush;
};

#endif // HEXCELL_H
