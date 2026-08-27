#ifndef LRCPAGE_H
#define LRCPAGE_H

#include <QWidget>
#include <QVector>
#include <QString>
#include <QPixmap>

namespace Ui {
class LrcPage;
}

class LrcPage : public QWidget
{
    Q_OBJECT

public:
    explicit LrcPage(QWidget *parent = nullptr);
    ~LrcPage();

    // 歌词行结构
    struct LyricLine
    {
        qint64 time;
        QString text;
        LyricLine(qint64 t = 0, const QString& txt = "") : time(t), text(txt) {}
    };

    // 解析歌词文件
    bool parseLrc(const QString& lrcPath);

    // 根据当前播放时间更新歌词显示
    void showLrcWord(int time);

    // 清空歌词显示
    void clearLrcDisplay();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;   // 处理隐藏按钮点击

private:
    int getLineLrcWordIndex(int time);
    QString getLineLrcWord(int index) const;

    Ui::LrcPage *ui;
    QVector<LyricLine> lrcLines;
    int m_lastIndex;
    bool m_hasLrc;
    QPixmap m_bgPixmap;   // 缓存背景图
};

#endif // LRCPAGE_H