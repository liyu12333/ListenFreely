#include "commonpage.h"
#include "ui_commonpage.h"
#include"listitembox.h"
#include"musiclist.h"
#include"qtmusic.h"

CommonPage::CommonPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CommonPage)
{
    ui->setupUi(this);
    connect(ui->pageMusicList, &QListWidget::doubleClicked, this, [=](const QModelIndex &index) {emit playMusicByIndex(this, index.row());});
    ui->pageMusicList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

CommonPage::~CommonPage()
{
    delete ui;
}
void CommonPage::setMusicListType(PageType pageType)
{
    this->pageType = pageType;
}
void CommonPage::setCommonPageUI(const QString &text, const QString &imagePath)
{
    ui->PageTittle->setText(text);
    ui->musicImageLabel->setPixmap(QPixmap(imagePath));
    ui->musicImageLabel->setScaledContents(true);

}
void CommonPage::reFresh(MusicList& musicList)
{
    ui->pageMusicList->clear();
    // 从musicList中分离出当前⻚⾯的所有⾳乐
    addMusicToMusicPage(musicList);
    // 遍历歌单，将歌单中的歌曲显⽰到界⾯
    for (auto musicId : musicListOfPage)
    {
        auto it = musicList.findMusicById(musicId);
        if (it == musicList.end())
            continue;

        ListItemBox* listItemBox = new ListItemBox(ui->pageMusicList);
        listItemBox->setMusicName(it->getMusicName());
        listItemBox->setSinger(it->getMusicSinger());
        listItemBox->setAlbumName(it->getMusicAlbumn());
        listItemBox->setLikeIcon(it->getIsLike());

        QListWidgetItem* listWidgetItem = new QListWidgetItem(ui->pageMusicList);
        listWidgetItem->setSizeHint(QSize(ui->pageMusicList->width(), 45));
        ui->pageMusicList->setItemWidget(listWidgetItem, listItemBox);
        // 接收ListItemBox发射的setLikeMusic信号
        connect(listItemBox, &ListItemBox::setIsLike, this, [=](bool isLike){
        emit updateLikeMusic(isLike, it->getMusicId());});
    }

    // 更新完成后刷新下界⾯
    repaint();
}
void CommonPage::addMusicToMusicPage(MusicList &musicList)
{
    // 将旧内容清空
    musicListOfPage.clear();

    for (auto& music : musicList)
    {
        switch (pageType)
        {
        case LOCAL_PAGE:
            musicListOfPage.push_back(music.getMusicId());
            break;

        case LIKE_PAGE:
        {
            if (music.getIsLike())
            {
                musicListOfPage.push_back(music.getMusicId());
            }
            break;
        }
        case HISTORY_PAGE:
        {
            if (music.getIsHistory())
            {
                musicListOfPage.push_back(music.getMusicId());
                break;
            }
        }

        default:
            break;
        }
    }
}
// ---- 新增：将音乐添加到播放列表 ----
void CommonPage::addMusicToPlayer(MusicList &musicList, PlaylistManager *playlist)
{
    for (const auto& music : musicList)
    {
        switch (pageType)
        {
        case LOCAL_PAGE:
            playlist->addMedia(music.getMusicUrl());
            break;

        case LIKE_PAGE:
            if (music.getIsLike())
            {
                playlist->addMedia(music.getMusicUrl());
            }
            break;

        case HISTORY_PAGE:
            if (music.getIsHistory())
            {
                playlist->addMedia(music.getMusicUrl());
            }
            break;

        default:
            break;
        }
    }
}
QString CommonPage::getMusicIdByIndex(int index) const
{
    if (index < 0 || index >= musicListOfPage.size())
    {
        qDebug() << "getMusicIdByIndex: 索引无效" << index;
        return QString();
    }
    return musicListOfPage.at(index);
}
void CommonPage::setImageLabel(const QPixmap& pixmap)
{
    // 假设你有一个 QLabel 用于显示封面，比如 musicCoverLabel
    // 如果没有，可以创建一个新的 QLabel 或使用现有的
    // 这里举例：如果你在 UI 中有一个 QLabel 叫 coverLabel
    // ui->coverLabel->setPixmap(pixmap);
    // ui->coverLabel->setScaledContents(true);

    // 如果你的 CommonPage 中没有封面显示控件，可以暂时空实现
    // 或者将图片存储为成员变量，供其他函数使用
    qDebug() << "CommonPage::setImageLabel called, pixmap size:" << pixmap.size();
}