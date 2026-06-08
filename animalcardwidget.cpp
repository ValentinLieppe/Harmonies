#include "animalcardwidget.h"
#include <QMouseEvent>
#include <QPixmap>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QDebug>
#include <QPushButton>

AnimalCardWidget::AnimalCardWidget(const CarteAnimal& carte, QWidget* parent)
    : QFrame(parent) {
    setFrameStyle(QFrame::StyledPanel | QFrame::Raised);
    setLineWidth(2);
    setFixedSize(90, 150); // Increased height to fit cubes
    setStyleSheet("background-color: #FFFDE7; border-radius: 10px; border: 1px solid #FBC02D;");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(2, 2, 2, 2);
    layout->setSpacing(2);
    
    QString cardName = QString::fromStdString(carte.getNom());
    
    // Image Loading
    QStringList potentialPaths;
    potentialPaths << QCoreApplication::applicationDirPath() + "/Cartes_Harmonies/" + cardName + ".png";
    potentialPaths << QCoreApplication::applicationDirPath() + "/../Resources/Cartes_Harmonies/" + cardName + ".png";
    potentialPaths << QDir::currentPath() + "/Cartes_Harmonies/" + cardName + ".png";
    potentialPaths << "/Users/valentin/LO21/Cartes_Harmonies/" + cardName + ".png";
        
    

    QString imagePath;
    for (const QString& path : potentialPaths) {
        if (QFile::exists(path)) { imagePath = path; break; }
    }

    if (!imagePath.isEmpty() && !QPixmap(imagePath).isNull()) {
        QLabel* imgLabel = new QLabel(this);
        imgLabel->setPixmap(QPixmap(imagePath).scaled(80, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        imgLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(imgLabel);
    } else {
        QLabel* nameLabel = new QLabel(cardName, this);
        nameLabel->setWordWrap(true);
        nameLabel->setAlignment(Qt::AlignCenter);
        nameLabel->setFont(QFont("Arial", 9, QFont::Bold));
        layout->addWidget(nameLabel);
    }

    // Cubes Area
    QWidget* cubesWidget = new QWidget(this);
    QHBoxLayout* cubesLayout = new QHBoxLayout(cubesWidget);
    cubesLayout->setContentsMargins(2, 2, 2, 2);
    cubesLayout->setSpacing(2);
    cubesLayout->setAlignment(Qt::AlignCenter);
    
    int remainingCubes = carte.getNbCubes() - carte.nbCubesPoses();
    for (int i = 0; i < remainingCubes; ++i) {
        QPushButton* cubeBtn = new QPushButton(this);
        cubeBtn->setFixedSize(12, 12);
        cubeBtn->setStyleSheet("background-color: orange; border: 1px solid darkorange;");
        cubeBtn->setCursor(Qt::PointingHandCursor);
        connect(cubeBtn, &QPushButton::clicked, this, &AnimalCardWidget::cubeClicked);
        cubesLayout->addWidget(cubeBtn);
    }
    
    layout->addWidget(cubesWidget);
    setToolTip(QString("%1\nCubes: %2/%3").arg(cardName).arg(carte.nbCubesPoses()).arg(carte.getNbCubes()));
}

void AnimalCardWidget::setClickable(bool clickable) {
    isClickable = clickable;
    if (isClickable) {
        setCursor(Qt::PointingHandCursor);
        setStyleSheet("background-color: #FFF9C4; border: 2px solid #FBC02D; border-radius: 10px;");
    } else {
        setCursor(Qt::ArrowCursor);
        setStyleSheet("background-color: #FFFDE7; border: 1px solid #FBC02D; border-radius: 10px;");
    }
}

void AnimalCardWidget::mousePressEvent(QMouseEvent* event) {
    if (isClickable && event->button() == Qt::LeftButton) {
        emit clicked();
    }
    QFrame::mousePressEvent(event);
}
