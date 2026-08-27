#ifndef MUSICSLIDER_H
#define MUSICSLIDER_H

#include <QWidget>
#include <QMouseEvent>
namespace Ui {
class MusicSlider;
}

class MusicSlider : public QWidget
{
    Q_OBJECT

public:
    explicit MusicSlider(QWidget *parent = nullptr);
    ~MusicSlider();
    void mousePressEvent(QMouseEvent *event); // 重写⿏标按下事件
    void mouseMoveEvent(QMouseEvent *event); // 重写⿏标滚动事件
    void mouseReleaseEvent(QMouseEvent *event); // 重写⿏标释放事件
    void moveSilder(); // 修改outLine的宽度为currentPos
    void setStep(float bf);
protected:
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;
private:
    Ui::MusicSlider *ui;
    bool m_isProgrammaticUpdate = false;   // 阻止鼠标事件干扰程序更新
    int currentPos; // 滑动条当前位置
    int maxWidth;     // 滑动条最大宽度（用于计算进度比例）
signals:
    void setMusicSliderPosition(float);
};

#endif // MUSICSLIDER_H
