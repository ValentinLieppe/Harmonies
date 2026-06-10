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
    setFrameStyle(QFrame::NoFrame);
    setMinimumSize(80, 130);
    
    // Force absolute transparency and no border for the outer frame
    setStyleSheet("AnimalCardWidget { background: transparent; border: none; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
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
        QLabel* imgLabel = new QLabel(this);
        QPixmap pix(fullImagePath);
        imgLabel->setPixmap(pix.scaled(100, 140, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        
        // Border radius directly on the image label
        imgLabel->setStyleSheet("border-radius: 10px; border: 1px solid #DDD; background-color: white;");
        imgLabel->setAlignment(Qt::AlignCenter);
        
        // Zoom Button - Back to Bottom-Right
        QPushButton* zoomBtn = new QPushButton("🔍", imgLabel);
        zoomBtn->setFixedSize(22, 22);
        zoomBtn->setStyleSheet("QPushButton { "
                               "background-color: rgba(255, 255, 255, 180); "
                               "border: 1px solid #CCC; "
                               "border-radius: 11px; "
                               "font-size: 11px; "
                               "} "
                               "QPushButton:hover { background-color: white; }");
        zoomBtn->setCursor(Qt::PointingHandCursor);
        connect(zoomBtn, &QPushButton::clicked, this, &AnimalCardWidget::onZoomClicked);
        
        // Positioned at bottom-right
        zoomBtn->move(110, 115); 

        layout->addWidget(imgLabel);
    } else {
        QLabel* nameLabel = new QLabel(animalName, this);
        nameLabel->setWordWrap(true);
        nameLabel->setAlignment(Qt::AlignCenter);
        nameLabel->setFont(QFont("Arial", 8, QFont::Bold));
        layout->addWidget(nameLabel);
    }

    // Cubes Area
    QWidget* cubesWidget = new QWidget(this);
    cubesWidget->setStyleSheet("background: transparent; border: none;");
    QHBoxLayout* cubesLayout = new QHBoxLayout(cubesWidget);
    cubesLayout->setContentsMargins(0, 0, 0, 0);
    cubesLayout->setSpacing(3);
    cubesLayout->setAlignment(Qt::AlignCenter);
    
    int remainingCubes = (int)(carte.getNbCubes() - carte.nbCubesPoses());
    for (int i = 0; i < remainingCubes; ++i) {
        QPushButton* cubeBtn = new QPushButton(this);
        cubeBtn->setFixedSize(12, 12);
        cubeBtn->setStyleSheet("QPushButton { "
                                "background-color: #E67E22; "
                                "border: 1px solid #D35400; "
                                "border-radius: 2px; "
                                "}");
        cubeBtn->setCursor(Qt::PointingHandCursor);
        connect(cubeBtn, &QPushButton::clicked, this, &AnimalCardWidget::cubeClicked);
        cubesLayout->addWidget(cubeBtn);
    }
    
    layout->addWidget(cubesWidget);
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
        // Highlight the image container
        for (auto child : findChildren<QLabel*>()) {
            if (!child->pixmap().isNull()) {
                child->setStyleSheet("border-radius: 10px; border: 2px solid #3498DB; background-color: #F0F7FF;");
            }
        }
    } else {
        setCursor(Qt::ArrowCursor);
        for (auto child : findChildren<QLabel*>()) {
            if (!child->pixmap().isNull()) {
                child->setStyleSheet("border-radius: 10px; border: 1px solid #EEE; background-color: #F9F9F9;");
            }
        }
    }
}

void AnimalCardWidget::mousePressEvent(QMouseEvent* event) {
    if (isClickable && event->button() == Qt::LeftButton) {
        emit clicked();
    }
    QFrame::mousePressEvent(event);
}
