#include "animalcardwidget.h"
#include <QMouseEvent>
#include <QPixmap>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QDebug>
#include <QPushButton>
#include <QDialog>

AnimalCardWidget::AnimalCardWidget(const CarteAnimal& carte, QWidget* parent)
    : QFrame(parent), animalName(QString::fromStdString(carte.getNom())) {
    setFrameStyle(QFrame::StyledPanel | QFrame::Raised);
    setLineWidth(2);
    setFixedSize(90, 160); // Slightly taller
    setStyleSheet("background-color: #FFFDE7; border-radius: 10px; border: 1px solid #FBC02D;");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(2, 2, 2, 2);
    layout->setSpacing(2);
    
    // Image Loading
    QStringList potentialPaths;
    potentialPaths << QCoreApplication::applicationDirPath() + "/Cartes_Harmonies/" + animalName + ".png";
    potentialPaths << QCoreApplication::applicationDirPath() + "/../Resources/Cartes_Harmonies/" + animalName + ".png";
    potentialPaths << QDir::currentPath() + "/Cartes_Harmonies/" + animalName + ".png";
    potentialPaths << "/Users/valentin/LO21/Cartes_Harmonies/" + animalName + ".png";

    for (const QString& path : potentialPaths) {
        if (QFile::exists(path)) { fullImagePath = path; break; }
    }

    if (!fullImagePath.isEmpty() && !QPixmap(fullImagePath).isNull()) {
        QWidget* imgContainer = new QWidget(this);
        QVBoxLayout* imgLayout = new QVBoxLayout(imgContainer);
        imgLayout->setContentsMargins(0,0,0,0);
        
        QLabel* imgLabel = new QLabel(this);
        imgLabel->setPixmap(QPixmap(fullImagePath).scaled(80, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        imgLabel->setAlignment(Qt::AlignCenter);
        imgLayout->addWidget(imgLabel);

        // Zoom Button
        QPushButton* zoomBtn = new QPushButton("🔍", this);
        zoomBtn->setFixedSize(22, 22);
        zoomBtn->setStyleSheet("background-color: rgba(255, 255, 255, 180); border: 1px solid #AAA; border-radius: 11px; font-size: 12px;");
        zoomBtn->setCursor(Qt::PointingHandCursor);
        zoomBtn->setToolTip("Agrandir l'image");
        connect(zoomBtn, &QPushButton::clicked, this, &AnimalCardWidget::onZoomClicked);
        
        // Position it at bottom-right of image
        zoomBtn->setParent(imgLabel);
        zoomBtn->move(58, 78);
        
        layout->addWidget(imgContainer);
    } else {
        QLabel* nameLabel = new QLabel(animalName, this);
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
    setToolTip(QString("%1\nCubes: %2/%3").arg(animalName).arg(carte.nbCubesPoses()).arg(carte.getNbCubes()));
}

void AnimalCardWidget::onZoomClicked() {
    if (fullImagePath.isEmpty()) return;
    
    QDialog* zoomDialog = new QDialog(this);
    zoomDialog->setWindowTitle("Aperçu - " + animalName);
    QVBoxLayout* layout = new QVBoxLayout(zoomDialog);
    
    QLabel* largeImg = new QLabel(zoomDialog);
    QPixmap pix(fullImagePath);
    if (!pix.isNull()) {
        largeImg->setPixmap(pix.scaled(600, 800, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    layout->addWidget(largeImg);
    
    QPushButton* closeBtn = new QPushButton("Fermer", zoomDialog);
    connect(closeBtn, &QPushButton::clicked, zoomDialog, &QDialog::accept);
    layout->addWidget(closeBtn);
    
    zoomDialog->exec();
    zoomDialog->deleteLater();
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
