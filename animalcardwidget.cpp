#include "animalcardwidget.h"
#include <QMouseEvent>
#include <QPixmap>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QDebug>
#include <QPushButton>
#include <QDialog>

AnimalCardWidget::AnimalCardWidget(const CarteAnimal& carte, QWidget* parent, bool faceDown)
    : QFrame(parent), animalName(QString::fromStdString(carte.getNom())), estEsprit(false), isFaceDown(faceDown) {
    setFrameStyle(QFrame::NoFrame);
    setMinimumSize(90, 140);
    setStyleSheet("AnimalCardWidget { background: transparent; border: none; }");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(3);
    
    if (isFaceDown) {
        QString backPath = QCoreApplication::applicationDirPath() + "/Images/facecachee.png";
        if (!QFile::exists(backPath)) backPath = QDir::currentPath() + "/Images/facecachee.png";
        if (!QFile::exists(backPath)) backPath = "Images/facecachee.png";

        QLabel* imgLabel = new QLabel(this);
        QPixmap pix(backPath);
        if (pix.isNull()) pix = QPixmap(100, 172); // Placeholder
        imgLabel->setPixmap(pix.scaled(100, 172, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        imgLabel->setStyleSheet("border-radius: 8px; border: 1px solid #333; background-color: transparent;");
        imgLabel->setAlignment(Qt::AlignCenter);
        mainLayout->addWidget(imgLabel);
    } else {
        QStringList potentialPaths;
        potentialPaths << QCoreApplication::applicationDirPath() + "/Cartes_Harmonies/" + animalName + ".png";
        potentialPaths << QDir::currentPath() + "/Cartes_Harmonies/" + animalName + ".png";
        for (const QString& path : potentialPaths) { if (QFile::exists(path)) { fullImagePath = path; break; } }

        if (!fullImagePath.isEmpty() && !QPixmap(fullImagePath).isNull()) {
            QLabel* imgLabel = new QLabel(this);
            imgLabel->setPixmap(QPixmap(fullImagePath).scaled(100, 172, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            imgLabel->setStyleSheet("border-radius: 8px; border: 1px solid #333; background-color: black;");
            imgLabel->setAlignment(Qt::AlignCenter);
            mainLayout->addWidget(imgLabel);
        } else {
            QLabel* nameLabel = new QLabel(animalName, this);
            nameLabel->setWordWrap(true);
            nameLabel->setAlignment(Qt::AlignCenter);
            nameLabel->setFont(QFont("Arial", 8, QFont::Bold));
            nameLabel->setStyleSheet("background-color: transparent; border: 1px solid #333; border-radius: 8px; min-height: 80px; color: #E0E0E0;");
            mainLayout->addWidget(nameLabel);
        }

        QWidget* bottomContainer = new QWidget(this);
        QHBoxLayout* bottomLayout = new QHBoxLayout(bottomContainer);
        bottomLayout->setContentsMargins(2, 0, 2, 0);
        bottomLayout->setSpacing(3);
        
        int remainingCubes = (int)(carte.getNbCubes() - carte.nbCubesPoses());
        for (int i = 0; i < remainingCubes; ++i) {
            QPushButton* cubeBtn = new QPushButton(this);
            cubeBtn->setFixedSize(12, 12);
            cubeBtn->setStyleSheet("QPushButton { background-color: #E67E22; border: 1px solid #D35400; border-radius: 2px; }");
            cubeBtn->setCursor(Qt::PointingHandCursor);
            connect(cubeBtn, &QPushButton::clicked, this, &AnimalCardWidget::cubeClicked);
            bottomLayout->addWidget(cubeBtn);
        }
        
        QPushButton* zoomBtn = new QPushButton("🔍", this);
        zoomBtn->setFixedSize(20, 20);
        zoomBtn->setStyleSheet("QPushButton { background-color: #fff; color: #AAA; border: 1px solid #444; border-radius: 10px; font-size: 9px; } QPushButton:hover { background-color: #333; border-color: #FBC02D; color: white; }");
        zoomBtn->setCursor(Qt::PointingHandCursor);
        connect(zoomBtn, &QPushButton::clicked, this, &AnimalCardWidget::onZoomClicked);
        bottomLayout->addWidget(zoomBtn);
        mainLayout->addWidget(bottomContainer);
    }
}


//Variante pour les cartes esprits
AnimalCardWidget::AnimalCardWidget(const CarteEsprit& carte, QWidget* parent, bool faceDown)
    : QFrame(parent), animalName(QString::fromStdString(carte.getNom())), estEsprit(true), isFaceDown(faceDown) {
    setFrameStyle(QFrame::NoFrame);
    setMinimumSize(90, 140);
    setStyleSheet("AnimalCardWidget { background: transparent; border: none; }");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(3);
    
    if (isFaceDown) {
        QString backPath = QCoreApplication::applicationDirPath() + "/Images/facecachee.png";
        if (!QFile::exists(backPath)) backPath = QDir::currentPath() + "/Images/facecachee.png";
        if (!QFile::exists(backPath)) backPath = "Images/facecachee.png";

        QLabel* imgLabel = new QLabel(this);
        QPixmap pix(backPath);
        if (pix.isNull()) pix = QPixmap(100, 172);
        imgLabel->setPixmap(pix.scaled(100, 172, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        imgLabel->setStyleSheet("border-radius: 8px; border: 1px solid #333; background-color: transparent;");
        imgLabel->setAlignment(Qt::AlignCenter);
        mainLayout->addWidget(imgLabel);
    } else {
        QStringList potentialPaths;
        potentialPaths << QCoreApplication::applicationDirPath() + "/Cartes_Harmonies/" + animalName + ".png";
        potentialPaths << QDir::currentPath() + "/Cartes_Harmonies/" + animalName + ".png";
        for (const QString& path : potentialPaths) { if (QFile::exists(path)) { fullImagePath = path; break; } }

        if (!fullImagePath.isEmpty() && !QPixmap(fullImagePath).isNull()) {
            QLabel* imgLabel = new QLabel(this);
            imgLabel->setPixmap(QPixmap(fullImagePath).scaled(100, 172, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            imgLabel->setStyleSheet("border-radius: 8px; border: 1px solid #333; background-color: transparent;");
            imgLabel->setAlignment(Qt::AlignCenter);
            mainLayout->addWidget(imgLabel);
        } else {
            QLabel* nameLabel = new QLabel(animalName, this);
            nameLabel->setWordWrap(true);
            nameLabel->setAlignment(Qt::AlignCenter);
            nameLabel->setFont(QFont("Arial", 8, QFont::Bold));
            nameLabel->setStyleSheet("background-color: transparent; border: 1px solid #AAA; border-radius: 8px; min-height: 80px; color: white;");
            mainLayout->addWidget(nameLabel);
        }

        QWidget* bottomContainer = new QWidget(this);
        QHBoxLayout* bottomLayout = new QHBoxLayout(bottomContainer);
        bottomLayout->setContentsMargins(2, 0, 2, 0);
        bottomLayout->setSpacing(3);
        
        if (!carte.estCompletee()) {
            QPushButton* cubeBtn = new QPushButton(this);
            cubeBtn->setFixedSize(12, 12);
            cubeBtn->setStyleSheet("QPushButton { background-color: white; border: 1px solid #CCC; border-radius: 2px; }");
            cubeBtn->setCursor(Qt::PointingHandCursor);
            connect(cubeBtn, &QPushButton::clicked, this, &AnimalCardWidget::cubeClicked);
            bottomLayout->addWidget(cubeBtn);
        }
        
        QPushButton* zoomBtn = new QPushButton("🔍", this);
        zoomBtn->setFixedSize(20, 20);
        zoomBtn->setStyleSheet("QPushButton { background-color: #fff; color: #AAA; border: 1px solid #444; border-radius: 10px; font-size: 9px; } QPushButton:hover { background-color: #333; border-color: #FBC02D; color: white; }");
        zoomBtn->setCursor(Qt::PointingHandCursor);
        connect(zoomBtn, &QPushButton::clicked, this, &AnimalCardWidget::onZoomClicked);
        bottomLayout->addWidget(zoomBtn);
        mainLayout->addWidget(bottomContainer);
    }
}

void AnimalCardWidget::onZoomClicked() {
    if (fullImagePath.isEmpty() || isFaceDown) return;
    QDialog* zoomDialog = new QDialog(this);
    zoomDialog->setWindowTitle("Aperçu - " + animalName);
    QVBoxLayout* layout = new QVBoxLayout(zoomDialog);
    QLabel* largeImg = new QLabel(zoomDialog);
    QPixmap pix(fullImagePath);
    if (!pix.isNull()) { largeImg->setPixmap(pix.scaled(600, 800, Qt::KeepAspectRatio, Qt::SmoothTransformation)); }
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
        for (auto child : findChildren<QLabel*>()) {
            if (!child->pixmap().isNull() || child->text() == animalName) {
                child->setStyleSheet("border-radius: 8px; border: 2px solid #FBC02D; background-color: #transparent;");
            }
        }
    } else {
        setCursor(Qt::ArrowCursor);
        for (auto child : findChildren<QLabel*>()) {
            if (!child->pixmap().isNull() || child->text() == animalName) {
                child->setStyleSheet("border-radius: 8px; border: 1px solid #333; background-color: transparent;");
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
