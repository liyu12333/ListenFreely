#ifndef BTFORM_H
#define BTFORM_H
#include<QPropertyAnimation>
#include <QWidget>
namespace Ui {
class btForm;
}

class btForm : public QWidget
{
    Q_OBJECT

public:
    explicit btForm(QWidget *parent = nullptr);
    ~btForm();
    // 设置图标 ⽂字 id

    void seticon(const QString &btIcon,const QString &conText,int pageId);
    int getPageId() const;
    void clearBackground();
    void showAnimal();
    void hideLineBox();
protected:
    // ⿏标点击事件
    virtual void mousePressEvent(QMouseEvent *event);

signals:
    void btClik(int pageId);
private:
    Ui::btForm *ui;
    int pageId;
    QPropertyAnimation*line1Animal;
    QPropertyAnimation*line2Animal;
    QPropertyAnimation*line3Animal;
    QPropertyAnimation*line4Animal;

};

#endif // BTFORM_H
