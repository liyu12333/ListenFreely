#ifndef COMMONPAGE_H
#define COMMONPAGE_H

#include <QWidget>
#include<musiclist.h>
#include "playlistmanager.h"
namespace Ui {
class CommonPage;
}
// 区分不同page⻚⾯
enum PageType
{
    LIKE_PAGE,      // 我喜欢⻚⾯
    LOCAL_PAGE,     // 本地下载⻚⾯
    HISTORY_PAGE    // 最近播放⻚⾯
};
class CommonPage : public QWidget
{
    Q_OBJECT

public:
    explicit CommonPage(QWidget *parent = nullptr);
    ~CommonPage();

    void setMusicListType(PageType musicListType);
    void setCommonPageUI(const QString&test,const QString& imagePAth);
    void addMusicToMusicPage(MusicList &musicList);
    void reFresh(MusicList& musicList);
    // ---- 新增：将音乐添加到播放列表 ----
    void addMusicToPlayer(MusicList &musicList, PlaylistManager *playlist);

    QString getMusicIdByIndex(int index) const;
    void setImageLabel(const QPixmap& pixmap);
signals:
    void updateLikeMusic(bool isLike, QString musicId);
    void playAll(PageType pageType);   // 播放全部按钮信号
    void playMusicByIndex(CommonPage* page, int index);
private:
    Ui::CommonPage *ui;
    PageType pageType;
    QVector<QString> musicListOfPage;   // 具体某个⻚⾯的⾳乐，将来只需要存储⾳乐的 id 即可
};

#endif // COMMONPAGE_H
