#ifndef RECBOXITEM_H
#define RECBOXITEM_H

#include <QWidget>

namespace Ui {
class RecBoxItem;
}

class RecBoxItem : public QWidget
{
    Q_OBJECT

public:
    explicit RecBoxItem(QWidget *parent = nullptr);
    ~RecBoxItem();

    //设置文本
    void setText(const QString& text);

    //设置图片
    void setImage(const QString& Imagepath);

    //初始化RecBoxItem

    bool eventFilter(QObject *watched, QEvent *event);

private:
    Ui::RecBoxItem *ui;
};

#endif // RECBOXITEM_H
