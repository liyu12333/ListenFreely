#include "lrcpage.h"
#include "ui_lrcpage.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QPainter>
#include <QPixmap>
#include <QMouseEvent>

LrcPage::LrcPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LrcPage)
    , m_lastIndex(-1)
    , m_hasLrc(false)
{
    ui->setupUi(this);

    // 强制开启背景样式（避免样式表失效）
    setAttribute(Qt::WA_StyledBackground, true);

    // 缓存背景图片
    m_bgPixmap = QPixmap(":/A1/picture.png");
    if (m_bgPixmap.isNull()) {
        qDebug() << "LrcPage: 背景图片加载失败，使用备用灰色";
    }

    // 将隐藏按钮提升到最上层，确保可点击
    ui->hideBtn->raise();
    // ★★★ 关键：连接按钮的 clicked 信号到隐藏窗口的槽 ★★★
    connect(ui->hideBtn, &QPushButton::clicked, this, &LrcPage::hide);
}

LrcPage::~LrcPage()
{
    delete ui;
}

// ------------------------------------------------------------
// 解析歌词文件
// ------------------------------------------------------------
bool LrcPage::parseLrc(const QString& lrcPath)
{
    lrcLines.clear();
    m_lastIndex = -1;
    m_hasLrc = false;

    QFile lrcFile(lrcPath);
    if (!lrcFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "歌词文件打开失败：" << lrcPath;
        clearLrcDisplay();
        return false;
    }

    QTextStream stream(&lrcFile);
    stream.setEncoding(QStringConverter::Utf8);

    while (!stream.atEnd()) {
        QString line = stream.readLine().trimmed();
        if (line.isEmpty())
            continue;

        int left = line.indexOf('[');
        int right = line.indexOf(']');
        if (left == -1 || right == -1 || right <= left + 1)
            continue;

        QString timeStr = line.mid(left + 1, right - left - 1);
        int colon = timeStr.indexOf(':');
        int dot = timeStr.indexOf('.');
        if (colon == -1)
            continue;

        int minutes = timeStr.mid(0, colon).toInt();
        int seconds = 0;
        int millis = 0;

        if (dot != -1) {
            seconds = timeStr.mid(colon + 1, dot - colon - 1).toInt();
            QString msStr = timeStr.mid(dot + 1);
            while (msStr.length() < 3) msStr.append('0');
            if (msStr.length() > 3) msStr = msStr.left(3);
            millis = msStr.toInt();
        } else {
            seconds = timeStr.mid(colon + 1).toInt();
        }

        qint64 lineTime = (minutes * 60 + seconds) * 1000 + millis;
        QString word = line.mid(right + 1).trimmed();
        if (!word.isEmpty()) {
            lrcLines.append(LyricLine(lineTime, word));
        }
    }

    lrcFile.close();

    // 按时间排序
    std::sort(lrcLines.begin(), lrcLines.end(),
              [](const LyricLine& a, const LyricLine& b) { return a.time < b.time; });

    qDebug() << "歌词解析完成，共" << lrcLines.size() << "行";

    if (!lrcLines.isEmpty()) {
        m_hasLrc = true;
        showLrcWord(0);
    } else {
        clearLrcDisplay();
    }

    return true;
}

// ------------------------------------------------------------
// 二分查找：返回最后一个时间 <= 当前时间的歌词行索引
// ------------------------------------------------------------
int LrcPage::getLineLrcWordIndex(int time)
{
    if (lrcLines.isEmpty())
        return -1;

    int left = 0, right = lrcLines.size() - 1;
    int result = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (lrcLines[mid].time <= time) {
            result = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return result;
}

// ------------------------------------------------------------
// 安全获取歌词文本
// ------------------------------------------------------------
QString LrcPage::getLineLrcWord(int index) const
{
    if (index < 0 || index >= lrcLines.size())
        return "";
    return lrcLines[index].text;
}

// ------------------------------------------------------------
// 清空所有歌词显示
// ------------------------------------------------------------
void LrcPage::clearLrcDisplay()
{
    ui->lineCenter->setText("当前歌曲无歌词");
    ui->line1->setText("");
    ui->line2->setText("");
    ui->line3->setText("");
    ui->line4->setText("");
    ui->line5->setText("");
    ui->line6->setText("");

    // 隐藏所有空行，减少渲染负担
    ui->line1->setVisible(false);
    ui->line2->setVisible(false);
    ui->line3->setVisible(false);
    ui->line4->setVisible(false);
    ui->line5->setVisible(false);
    ui->line6->setVisible(false);
}

// ------------------------------------------------------------
// 根据当前播放时间更新歌词显示（优化版）
// ------------------------------------------------------------
void LrcPage::showLrcWord(int time)
{
    int index = getLineLrcWordIndex(time);
    if (index == -1) {
        if (m_lastIndex != -1 || !m_hasLrc) {
            clearLrcDisplay();
            m_lastIndex = -1;
            m_hasLrc = false;
        }
        return;
    }

    // 只有索引变化时才更新 UI
    if (index != m_lastIndex) {
        m_lastIndex = index;
        m_hasLrc = true;

        // 一次性获取所有歌词文本
        QStringList texts;
        texts << getLineLrcWord(index - 3)
              << getLineLrcWord(index - 2)
              << getLineLrcWord(index - 1)
              << getLineLrcWord(index)
              << getLineLrcWord(index + 1)
              << getLineLrcWord(index + 2)
              << getLineLrcWord(index + 3);

        // 更新显示
        ui->line1->setText(texts[0]);
        ui->line2->setText(texts[1]);
        ui->line3->setText(texts[2]);
        ui->lineCenter->setText(texts[3]);
        ui->line4->setText(texts[4]);
        ui->line5->setText(texts[5]);
        ui->line6->setText(texts[6]);

        // 控制可见性：有文本才显示，否则隐藏（减少渲染负担）
        ui->line1->setVisible(!texts[0].isEmpty());
        ui->line2->setVisible(!texts[1].isEmpty());
        ui->line3->setVisible(!texts[2].isEmpty());
        ui->line4->setVisible(!texts[4].isEmpty());
        ui->line5->setVisible(!texts[5].isEmpty());
        ui->line6->setVisible(!texts[6].isEmpty());
    }
}

// ------------------------------------------------------------
// 绘制背景（使用缓存的图片）
// ------------------------------------------------------------
void LrcPage::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    if (!m_bgPixmap.isNull()) {
        painter.drawPixmap(rect(), m_bgPixmap.scaled(size(), Qt::KeepAspectRatioByExpanding));
    } else {
        painter.fillRect(rect(), Qt::darkGray);
    }
    QWidget::paintEvent(event);
}

// ------------------------------------------------------------
// 鼠标点击事件（处理隐藏按钮点击）
// ------------------------------------------------------------
void LrcPage::mousePressEvent(QMouseEvent *event)
{
    // 如果点击位置在 hideBtn 区域内，则隐藏窗口
    if (ui->hideBtn->geometry().contains(event->pos())) {
        this->hide();
        return;
    }
    QWidget::mousePressEvent(event);
}