#include "musicslider.h"
#include "ui_musicslider.h"

MusicSlider::MusicSlider(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MusicSlider)
{
    ui->setupUi(this);

    ui->outLine->setAutoFillBackground(true);
    ui->outLine->setStyleSheet("background-color: #3399FF;");
    this->setStyleSheet("background-color: #F0F0F0;");

    currentPos = 0;
    maxWidth = width();
    moveSilder();
}

MusicSlider::~MusicSlider()
{
    delete ui;
}

void MusicSlider::mousePressEvent(QMouseEvent *event)
{
    if (m_isProgrammaticUpdate) return;
    currentPos = event->pos().x();
    if (currentPos < 0) currentPos = 0;
    if (currentPos > maxWidth) currentPos = maxWidth;
    moveSilder();
}

void MusicSlider::mouseMoveEvent(QMouseEvent *event)
{
    if (m_isProgrammaticUpdate) return;
    QRect rect = QRect(0, 0, width(), height());
    QPoint pos = event->pos();
    if (!rect.contains(pos)) return;

    if (event->buttons() == Qt::LeftButton) {
        currentPos = event->pos().x();
        if (currentPos < 0) currentPos = 0;
        if (currentPos > maxWidth) currentPos = maxWidth;
        moveSilder();
    }
}

void MusicSlider::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_isProgrammaticUpdate) return;
    currentPos = event->pos().x();
    if (currentPos < 0) currentPos = 0;
    if (currentPos > maxWidth) currentPos = maxWidth;
    moveSilder();
    emit setMusicSliderPosition((float)currentPos / (float)maxWidth);
}

void MusicSlider::moveSilder()
{
    ui->outLine->setGeometry(0, 8, currentPos, 6);   // 高度改为 6，更明显
}

void MusicSlider::setStep(float ratio)
{
    m_isProgrammaticUpdate = true;

    if (maxWidth <= 0) {
        maxWidth = width();
    }

    ratio = qBound(0.0f, ratio, 1.0f);
    currentPos = static_cast<int>(maxWidth * ratio);
    if (currentPos > maxWidth) currentPos = maxWidth;
    if (currentPos < 0) currentPos = 0;

    moveSilder();

    m_isProgrammaticUpdate = false;
}

void MusicSlider::resizeEvent(QResizeEvent *event)
{
    maxWidth = width();
    if (currentPos > maxWidth) currentPos = maxWidth;
    moveSilder();
}

void MusicSlider::showEvent(QShowEvent *event)
{
    maxWidth = width();
    moveSilder();
}