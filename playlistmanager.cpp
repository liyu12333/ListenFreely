#include "playlistmanager.h"
#include <QRandomGenerator>
#include <QDebug>

PlaylistManager::PlaylistManager(QObject *parent)
    : QObject(parent)
    , currentIdx(-1)
    , mode(Loop)   // 默认列表循环
{
}

// ---- 播放列表管理 ----

void PlaylistManager::addMedia(const QUrl &url)
{
    if (url.isEmpty()) return;
    mediaList.append(url);
    if (currentIdx == -1) {
        currentIdx = 0;
        emit currentIndexChanged(currentIdx);
    }
}

void PlaylistManager::addMedias(const QList<QUrl> &urls)
{
    for (const QUrl &url : urls) {
        addMedia(url);
    }
}

void PlaylistManager::clear()
{
    mediaList.clear();
    currentIdx = -1;
}

int PlaylistManager::mediaCount() const
{
    return mediaList.size();
}

QUrl PlaylistManager::currentMedia() const
{
    if (currentIdx >= 0 && currentIdx < mediaList.size()) {
        return mediaList.at(currentIdx);
    }
    return QUrl();
}

int PlaylistManager::currentIndex() const
{
    return currentIdx;
}

void PlaylistManager::setCurrentIndex(int index)
{
    if (index >= 0 && index < mediaList.size()) {
        currentIdx = index;
        emit currentIndexChanged(currentIdx);
    }
}

// ---- 播放控制 ----

void PlaylistManager::next()
{
    if (mediaList.isEmpty()) return;

    switch (mode) {
    case Sequential:
        if (currentIdx < mediaList.size() - 1) {
            currentIdx++;
        } else {
            // 顺序播放结束，不循环
            return;
        }
        break;

    case Loop:
        currentIdx = (currentIdx + 1) % mediaList.size();
        break;

    case Random:
        currentIdx = QRandomGenerator::global()->bounded(mediaList.size());
        break;

    case CurrentItemInLoop:
        // 单曲循环：索引不变
        break;
    }

    emit currentIndexChanged(currentIdx);
}

void PlaylistManager::previous()
{
    if (mediaList.isEmpty()) return;

    switch (mode) {
    case Sequential:
    case Loop:
        if (currentIdx > 0) {
            currentIdx--;
        } else {
            currentIdx = mediaList.size() - 1;
        }
        break;

    case Random:
        currentIdx = QRandomGenerator::global()->bounded(mediaList.size());
        break;

    case CurrentItemInLoop:
        // 单曲循环：索引不变
        break;
    }

    emit currentIndexChanged(currentIdx);
}

// ---- 播放模式 ----

void PlaylistManager::setPlaybackMode(PlaybackMode mode)
{
    this->mode = mode;
    emit playbackModeChanged(mode);
}

PlaybackMode PlaylistManager::playbackMode() const
{
    return mode;
}