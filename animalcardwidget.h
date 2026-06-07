#ifndef ANIMALCARDWIDGET_H
#define ANIMALCARDWIDGET_H

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>
#include "carte_animal.h"

class AnimalCardWidget : public QFrame {
    Q_OBJECT
public:
    explicit AnimalCardWidget(const CarteAnimal& carte, QWidget* parent = nullptr);
    void setClickable(bool clickable);

signals:
    void clicked();
    void cubeClicked();

protected:
    void mousePressEvent(QMouseEvent* event) override;

private:
    bool isClickable = false;
};

#endif // ANIMALCARDWIDGET_H
