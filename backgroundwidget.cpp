#include "backgroundwidget.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>

BackgroundWidget::BackgroundWidget(QWidget* parent)
    : QWidget(parent) {
    
    QString imgPath = QCoreApplication::applicationDirPath() + "/Images/background.png";
    if (!QFile::exists(imgPath)) imgPath = QDir::currentPath() + "/Images/background.png";
    if (!QFile::exists(imgPath)) imgPath = "Images/background.png";
    
    background.load(imgPath);
    setAttribute(Qt::WA_StyledBackground, false); // Prevent stylesheet from filling background
}

void BackgroundWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);

    if (background.isNull()) return;

    QSize wSize = size();
    QSize imgSize = background.size();

    double scale = std::max(
        double(wSize.width()) / imgSize.width(),
        double(wSize.height()) / imgSize.height()
    );

    QSize newSize(
        imgSize.width() * scale,
        imgSize.height() * scale
    );

    QPixmap scaled = background.scaled(
        newSize,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
    );

    int x = (wSize.width() - scaled.width()) / 2;
    int y = (wSize.height() - scaled.height()) / 2;

    p.drawPixmap(x, y, scaled);
}
