#ifndef PLAYLISTMANAGER_H
#define PLAYLISTMANAGER_H

#include <QObject>
#include <QList>
#include <QUrl>

// 播放模式枚举（模拟 QMediaPlaylist::PlaybackMode）
enum PlaybackMode {
    Sequential,         // 顺序播放（播完停止）
    Loop,               // 列表循环（播完从头继续）
    Random,             // 随机播放
    CurrentItemInLoop   // 单曲循环
};

class PlaylistManager : public QObject
{
    Q_OBJECT

public:
    explicit PlaylistManager(QObject *parent = nullptr);

    // ---- 播放列表管理 ----
    void addMedia(const QUrl &url);
    void addMedias(const QList<QUrl> &urls);
    void clear();
    int mediaCount() const;
    QUrl currentMedia() const;
    int currentIndex() const;

    // ---- 播放控制 ----
    void next();
    void previous();
    void setCurrentIndex(int index);

    // ---- 播放模式 ----
    void setPlaybackMode(PlaybackMode mode);
    PlaybackMode playbackMode() const;

signals:
    void currentIndexChanged(int index);
    void playbackModeChanged(PlaybackMode mode);

private:
    QList<QUrl> mediaList;
    int currentIdx;
    PlaybackMode mode;
};

#endif // PLAYLISTMANAGER_H