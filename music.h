#ifndef MUSIC_H
#define MUSIC_H

#include <QWidget>
#include "volumetool.h"
#include "musiclist.h"
#include <QMediaPlayer>
#include "playlistmanager.h"
#include "commonpage.h"
#include <QAudioOutput>
#include "lrcpage.h"
#include <QPropertyAnimation>
#include <QSqlDatabase>
#include <QSqlQuery>
QT_BEGIN_NAMESPACE
namespace Ui {
class music;
}
QT_END_NAMESPACE

/**
 * @brief 主窗口类，继承自 QWidget，负责整个音乐播放器的界面和逻辑
 */
class music : public QWidget
{
    Q_OBJECT

public:
    explicit music(QWidget *parent = nullptr);
    ~music() override;

    void initui();                      // 初始化用户界面
    QJsonArray randomPiction();         // 生成随机推荐图片的数据
    void connectSignalAndSlots();       // 连接所有信号槽

private slots:
    // ---------- 窗口控制 ----------
    void on_pushButton_4_clicked();     // 关闭窗口

    // ---------- 导航栏切换 ----------
    void onBtFormClick(int pageId);     // 点击左侧导航按钮，切换右侧页面

    // ---------- 音量控制 ----------
    void on_volume_clicked();           // 点击音量按钮，显示音量调节面板

    // ---------- 添加本地音乐 ----------
    void on_addLocal_clicked();         // 添加本地音乐文件到库中

    // ---------- 更新“我喜欢”状态 ----------
    void onUpdateLikeMusic(bool isLike, QString musicId);  // 更新歌曲的收藏状态

    // ---------- 播放控制相关 ----------
    void initPlayer();                  // 初始化播放器、播放列表、音频输出
    void onPlayClicked();              // 播放/暂停
    void onPlayUpClicked();            // 上一曲
    void onPlayDownClicked();          // 下一曲
    void onPlaybackModeClicked();      // 切换播放模式（列表循环/随机/单曲循环）
    void onPlaybackModeChanged(PlaybackMode mode);  // 播放模式改变时更新图标
    void onPlayStateChanged();         // 播放状态改变时更新播放按钮图标

    // ---------- 播放全部 ----------
    void onPlayAll(PageType pageType); // 播放指定页面的全部歌曲
    void playAllOfCommonPage(CommonPage* commonPage, int index); // （备用）播放全部

    // ---------- 双击播放 ----------
    void playMusicByIndex(CommonPage* page, int index);  // 根据页面和索引播放歌曲

    // ---------- 播放列表索引变化 ----------
    void onCurrentIndexChanged(int index);  // 当前播放索引改变时标记历史记录

    // ---------- 音量控制（来自 VolumeTool） ----------
    void setMusicSilence(bool isMuted);   // 设置静音状态
    void setPlayerVolume(int volume);     // 设置音量大小（0~100）

    // ---------- 时间与进度条 ----------
    void onDurationChanged(qint64 duration);   // 歌曲总时长改变时更新界面
    void onPositionChanged(qint64 position);   // 播放位置改变时更新时间显示和进度条
    void onMusicSliderChanged(float value);   // 用户拖动进度条时跳转

    // ---------- 元数据（歌曲信息、封面） ----------
    void onMetaDataAvailableChanged(bool available);  // 元数据可用时更新歌名、歌手、封面

    // ---------- 歌词窗口 ----------
    void onLrcWordClicked();            // 点击歌词按钮，显示歌词窗口

protected:
    // ---------- 窗口拖拽（无边框窗口） ----------
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    Ui::music *ui;                      // UI 指针
    QPoint dragPosition;                // 窗口拖拽起始位置
    MusicList musicList;               // 歌曲列表管理类
    VolumeTool* volumeTool;            // 音量调节面板

    QMediaPlayer* player;              // 播放器对象
    PlaylistManager* playlist;         // 播放列表管理器
    QAudioOutput* audioOutput;         // 音频输出设备
    CommonPage* currentPage;           // 当前显示的页面（用于获取歌曲索引）
    int curPlayMusicIndex;             // 当前正在播放的歌曲在播放列表中的索引

    LrcPage* lrcPage;                 // 歌词窗口
    QPropertyAnimation* lrcAnimation;  // 歌词窗口弹出动画

    //数据库相应的代码函数
    QSqlDatabase sqlite;
    void initSQLite();

    void initMusicList();

};

#endif // MUSIC_H