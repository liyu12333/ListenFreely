#include "btform.h"
#include "ui_btform.h"
#include<QPropertyAnimation>

btForm::btForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::btForm)
{
    ui->setupUi(this);

    //设置line1的动画效果
    line1Animal = new QPropertyAnimation(ui->line1, "geometry", this);
    line1Animal->setDuration(1500);
    line1Animal->setKeyValueAt(0, QRect(0, 15, 2, 0));
    line1Animal->setKeyValueAt(0.5, QRect(0, 0, 2, 15));
    line1Animal->setKeyValueAt(1, QRect(0, 15, 2, 0));
    line1Animal->setLoopCount(-1);
    //设置line2的动画效果
    line2Animal = new QPropertyAnimation(ui->line2, "geometry", this);
    line2Animal->setDuration(1600);
    line2Animal->setKeyValueAt(0, QRect(7, 15, 2, 0));
    line2Animal->setKeyValueAt(0.5, QRect(7, 0, 2, 15));
    line2Animal->setKeyValueAt(1, QRect(7, 15, 2, 0));
    line2Animal->setLoopCount(-1);
    //设置line3的动画效果
    line3Animal = new QPropertyAnimation(ui->line3, "geometry", this);
    line3Animal->setDuration(1700);
    line3Animal->setKeyValueAt(0, QRect(14, 15, 2, 0));
    line3Animal->setKeyValueAt(0.5, QRect(14, 0, 2, 15));
    line3Animal->setKeyValueAt(1, QRect(14, 15, 2, 0));
    line3Animal->setLoopCount(-1);
    //设置line4的动画效果
    line4Animal = new QPropertyAnimation(ui->line4, "geometry", this);
    line4Animal->setDuration(1800);
    line4Animal->setKeyValueAt(0, QRect(21, 15, 2, 0));
    line4Animal->setKeyValueAt(0.5, QRect(21, 0, 2, 15));
    line4Animal->setKeyValueAt(1, QRect(21, 15, 2, 0));
    line4Animal->setLoopCount(-1);

    ui->lineBox->hide();
}
btForm::~btForm()
{
    delete ui;
}
void btForm::seticon(const QString &btIcon,const QString &btText,int pageId)
{
    // 设置⾃定义按钮的图⽚、⽂字、以及id
    ui->btIcon->setPixmap(QPixmap(btIcon));
    //设置按钮文本
    ui->btText->setText(btText);
    //将按钮和MUsic中的Page页面进行关联
    this->pageId=pageId;
}
void btForm::hideLineBox()
{
    ui->lineBox->hide();
}
int btForm::getPageId() const
{
    return pageId;
}
void btForm::clearBackground()
{
    qDebug() << "clearBackground called for page" << pageId;
    ui->btStyle->setStyleSheet(
        "#btStyle { background: transparent !important; }"
        "#btText { color: #333333 !important; }"
        );
}
void btForm::mousePressEvent(QMouseEvent *event)
{
    (void)event;
    qDebug() << "mousePressEvent for page" << pageId;
    ui->btStyle->setStyleSheet(
        "#btStyle { background: rgb(30,206,154) !important; }"
        "#btText { background: transparent !important; color: #FFFFFF !important; }"
        );
    showAnimal();
    emit btClik(pageId);
    /*(void)event;
    qDebug() << "mousePressEvent for page" << pageId;
    ui->btStyle->setStyleSheet(
        "#btStyle{ background: rgb(30,206,154); }"
        "#btText{ background: transparent; color: #FFFFFF; }"
        );
    showAnimal();
    emit btClik(pageId);*/
}
void btForm::showAnimal()
{
    ui->lineBox->show();
    line1Animal->start();
    line2Animal->start();
    line3Animal->start();
    line4Animal->start();

}