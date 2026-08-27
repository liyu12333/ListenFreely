/*#include "qtmusic.h"
#include<QUuid>
#include<QMediaPlayer>
#include <QCoreApplication>
QTMusic::QTMusic()
    :isLike(false)
    ,isHistory(false)
{

}

QTMusic::QTMusic(QUrl url)
    :isLike(false)
    ,isHistory(false)
    ,musicUrl(url)
{
    //读取url对应的歌曲文件的信息，解析出元数据
    //歌曲名称，歌曲作者，歌曲专辑，歌曲持续时长
    musicId=QUuid::createUuid().toString();
    parseMediaMetaMusic();
}
void QTMusic::setMusicName(const QString&musicName)
{
    this->musicName=musicName;
}
void QTMusic::setMusicSinger(const QString&musicSinger)
{
    this->musicSinger=musicSinger;
}
void QTMusic::setMusicAlbumn(const QString&musicAlbumn)
{
    this->musicAlbumn=musicAlbumn;
}
void QTMusic::setDuration(qint64 duration)
{
    this->duration=duration;
}
void QTMusic::setIsLike(bool isLike)
{
    this->isLike=isLike;
}
void QTMusic::setIsHistory(bool isHistory)
{
    this->isHistory=isHistory;
}
void QTMusic::setMusicUrl(QUrl musicUrl)
{
    this->musicUrl=musicUrl;
}

QString QTMusic::getMusicName()const
{
    return musicName;
}
QString QTMusic::getMusicSinger()const
{
    return musicSinger;
}
QString QTMusic::getMusicAlbumn()const
{
    return musicAlbumn;
}
qint64 QTMusic::getDuration()const
{
    return duration;
}
bool QTMusic::getIsLike()const
{
    return isLike;
}
bool QTMusic::getIsHistory()const
{
    return isHistory;
}
QUrl QTMusic::getMusicUrl()const
{
    return musicUrl;
}

QString QTMusic::getMusicId() const
{
    return musicId;
}

void QTMusic::parseMediaMetaMusic()
{
    //1,创建媒体播放对象
    QMediaPlayer player;
    //2,设置媒体源，依靠setSource方法解析元数据
    player.setSource(musicUrl);
    //3，因为不会等待音乐的加载就立刻返回
    //  因此在通过mediaMeta方法获取元数据时，需要保证媒体已经添加完毕
    //可以通过isMetaDataAvailable检测数据是否有效
    //如果该方法返回true，说明加载完成
    while(!player.isMetaDataAvailable())
    {
        QCoreApplication::processEvents();
    }
}
*/
#include "qtmusic.h"
#include <QUuid>
#include <QMediaPlayer>
#include <QMediaMetaData>
#include <QEventLoop>
#include <QTimer>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>

// ---------- 构造函数 ----------
QTMusic::QTMusic()
    : isLike(false)
    , isHistory(false)
    , duration(0)
{
}

QTMusic::QTMusic(QUrl url)
    : isLike(false)
    , isHistory(false)
    , musicUrl(url)
    , duration(0)
{
    musicId = QUuid::createUuid().toString();
    parseMediaMetaMusic();
}

// ---------- 拷贝构造函数 ----------
QTMusic::QTMusic(const QTMusic &other)
    : musicId(other.musicId)
    , musicName(other.musicName)
    , musicSinger(other.musicSinger)
    , musicAlbumn(other.musicAlbumn)
    , duration(other.duration)
    , isLike(other.isLike)
    , isHistory(other.isHistory)
    , musicUrl(other.musicUrl)
{
}

// ---------- 赋值运算符 ----------
QTMusic& QTMusic::operator=(const QTMusic &other)
{
    if (this != &other) {
        musicId = other.musicId;
        musicName = other.musicName;
        musicSinger = other.musicSinger;
        musicAlbumn = other.musicAlbumn;
        duration = other.duration;
        isLike = other.isLike;
        isHistory = other.isHistory;
        musicUrl = other.musicUrl;
    }
    return *this;
}

// ---------- Setter ----------
void QTMusic::setMusicName(const QString &musicName) { this->musicName = musicName; }
void QTMusic::setMusicSinger(const QString &musicSinger) { this->musicSinger = musicSinger; }
void QTMusic::setMusicAlbumn(const QString &musicAlbumn) { this->musicAlbumn = musicAlbumn; }
void QTMusic::setDuration(qint64 duration) { this->duration = duration; }
void QTMusic::setIsLike(bool isLike) { this->isLike = isLike; }
void QTMusic::setIsHistory(bool isHistory) { this->isHistory = isHistory; }
void QTMusic::setMusicUrl(QUrl musicUrl) { this->musicUrl = musicUrl; }

// ---------- Getter ----------
QString QTMusic::getMusicName() const { return musicName; }
QString QTMusic::getMusicSinger() const { return musicSinger; }
QString QTMusic::getMusicAlbumn() const { return musicAlbumn; }
qint64 QTMusic::getDuration() const { return duration; }
bool QTMusic::getIsLike() const { return isLike; }
bool QTMusic::getIsHistory() const { return isHistory; }
QUrl QTMusic::getMusicUrl() const { return musicUrl; }
QString QTMusic::getMusicId() const { return musicId; }

// ---------- 解析元数据（同步，带超时） ----------
void QTMusic::parseMediaMetaMusic()
{
    if (musicUrl.isEmpty()) {
        qWarning() << "QTMusic: musicUrl is empty, cannot parse metadata.";
        return;
    }

    QMediaPlayer player;
    player.setSource(musicUrl);

    QEventLoop loop;
    bool metaLoaded = false;

    QObject::connect(&player, &QMediaPlayer::mediaStatusChanged,
                     [&](QMediaPlayer::MediaStatus status) {
                         if (status == QMediaPlayer::LoadedMedia || status == QMediaPlayer::BufferedMedia) {
                             QMediaMetaData meta = player.metaData();

                             // 尝试读取标题
                             QVariant title = meta.value(QMediaMetaData::Title);

                             if (title.isValid()) {
                                 // ✅ 成功读取到标题，尝试读取其他字段
                                 QVariant author = meta.value(QMediaMetaData::Author);
                                 if (!author.isValid() || author.toString().isEmpty()) {
                                     author = meta.value(QMediaMetaData::ContributingArtist);
                                 }
                                 if (!author.isValid() || author.toString().isEmpty()) {
                                     author = meta.value(QMediaMetaData::AlbumArtist);
                                 }

                                 QVariant album = meta.value(QMediaMetaData::AlbumTitle);
                                 QVariant dur = meta.value(QMediaMetaData::Duration);

                                 musicName = title.toString();
                                 if (author.isValid()) musicSinger = author.toString();
                                 if (album.isValid()) musicAlbumn = album.toString();
                                 if (dur.isValid()) duration = dur.toLongLong();

                                 qDebug() << "QTMusic: metadata loaded:" << musicName << musicSinger << musicAlbumn;
                                 metaLoaded = true;
                             } else {
                                 // ❌ 没有有效的标题，设置默认值
                                 qDebug() << "QTMusic: no valid title found, using defaults.";
                                 musicName = "未知歌曲";
                                 musicSinger = "未知歌手";
                                 musicAlbumn = "未知专辑";
                                 duration = 0;
                             }

                             // ✅ 无论成功还是失败，都退出事件循环
                             loop.quit();
                         }
                     }
                     );

    // 超时处理
    QTimer::singleShot(3000, &loop, [&]() {
        qWarning() << "QTMusic: metadata loading timeout (3s) for:" << musicUrl.toString();
        if (!metaLoaded) {
            musicName = "未知歌曲";
            musicSinger = "未知歌手";
            musicAlbumn = "未知专辑";
            duration = 0;
        }
        loop.quit();
    });

    loop.exec();

    qDebug() << "QTMusic parse result:" << musicName << musicSinger << musicAlbumn << duration;
}


QString QTMusic::getLrcFilePath() const
{
    // ⾳频⽂件和LRC⽂件在⼀个⽂件夹下
    // 直接将⾳频⽂件的后缀替换为.lrc
    QString path = musicUrl.toLocalFile();
    path.replace(".mp3", ".lrc");
    path.replace(".flac", ".lrc");
    path.replace(".mpga", ".lrc");
    return path;
}

void QTMusic::setMusicId(const QString &id)
{
    musicId = id;
}

void QTMusic::insertMusicToDB() const
{
    QSqlQuery query;

    // 检查是否存在
    query.prepare("SELECT EXISTS (SELECT 1 FROM musicInfo WHERE musicId = ?)");
    query.addBindValue(musicId);
    if (!query.exec()) {
        qDebug() << "查询失败：" << query.lastError().text();
        return;
    }

    query.next();
    bool exists = query.value(0).toBool();

    if (exists) {
        // 更新
        query.prepare("UPDATE musicInfo SET isLike = ?, isHistory = ? WHERE musicId = ?");
        query.addBindValue(isLike ? 1 : 0);
        query.addBindValue(isHistory ? 1 : 0);
        query.addBindValue(musicId);
        if (!query.exec()) {
            qDebug() << "更新失败：" << query.lastError().text();
        }
    } else {
        // 插入
        query.prepare(
            "INSERT INTO musicInfo (musicId, musicName, musicSinger, albumName, duration, musicUrl, isLike, isHistory) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?)"
            );
        query.addBindValue(musicId);
        query.addBindValue(musicName);
        query.addBindValue(musicSinger);
        query.addBindValue(musicAlbumn);
        query.addBindValue(duration);
        query.addBindValue(musicUrl.toLocalFile());
        query.addBindValue(isLike ? 1 : 0);
        query.addBindValue(isHistory ? 1 : 0);

        if (!query.exec()) {
            qDebug() << "插入失败：" << query.lastError().text();
        }
    }
}























