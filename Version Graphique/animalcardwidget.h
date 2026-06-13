#ifndef ANIMALCARDWIDGET_H
#define ANIMALCARDWIDGET_H

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>
#include "carte_animal.h"

class AnimalCardWidget : public QFrame {
    Q_OBJECT
public:
    explicit AnimalCardWidget(const CarteAnimal& carte, QWidget* parent = nullptr, bool faceDown = false);
    explicit AnimalCardWidget(const CarteEsprit& carte, QWidget* parent = nullptr, bool faceDown = false);
    void setClickable(bool clickable);

signals:
    void clicked();
    void cubeClicked();

private slots:
    void onZoomClicked();

protected:
    void mousePressEvent(QMouseEvent* event) override;

private:
    bool isClickable = false;
    bool estEsprit = false;
    bool isFaceDown = false;
    QString fullImagePath;
    QString animalName;
};

#endif // ANIMALCARDWIDGET_H
