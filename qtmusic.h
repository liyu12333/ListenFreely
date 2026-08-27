/*#ifndef QTMUSIC_H
#define QTMUSIC_H
#include<QUrl>
class QTMusic
{
public:
    QTMusic();
    QTMusic(QUrl url);
    void setMusicName(const QString&musicName);
    void setMusicSinger(const QString&musicSinger);
    void setMusicAlbumn(const QString&musicAlbumn);
    void setDuration(qint64 duration);
    void setIsLike(bool isLike);
    void setIsHistory(bool isHistory);
    void setMusicUrl(QUrl musicUrl);

    QString getMusicName()const;
    QString getMusicSinger()const;
    QString getMusicAlbumn()const;
    qint64 getDuration()const;
    bool getIsLike()const;
    bool getIsHistory()const;
    QUrl getMusicUrl()const;
    QString getMusicId()const;
private:
    void parseMediaMetaMusic();
private:
    QString musicId;
    //音乐名称
    QString musicName;
    //音乐作者
    QString musicSinger;
    //音乐专辑
    QString musicAlbumn;
    //持续时长--long long
    qint64 duration;
    //是否收藏（是否喜欢）
    bool isLike;
    //是否为历史播放
    bool isHistory;
    //音乐QUrl
    QUrl musicUrl;
};
#endif // QTMUSIC_H*/
#ifndef QTMUSIC_H
#define QTMUSIC_H
#include <QObject>
#include <QUrl>
#include <QString>
class QTMusic
{
public:
    // 默认构造函数
    QTMusic();
    // 带 URL 的构造函数（自动解析元数据）
    explicit QTMusic(QUrl url);
    // 拷贝构造函数（支持 QList 存储）
    QTMusic(const QTMusic &other);
    // 赋值运算符
    QTMusic& operator=(const QTMusic &other);
    // 设置函数
    void setMusicName(const QString &musicName);
    void setMusicSinger(const QString &musicSinger);
    void setMusicAlbumn(const QString &musicAlbumn);
    void setDuration(qint64 duration);
    void setIsLike(bool isLike);
    void setIsHistory(bool isHistory);
    void setMusicUrl(QUrl musicUrl);
    // 获取函数
    QString getMusicName() const;
    QString getMusicSinger() const;
    QString getMusicAlbumn() const;
    qint64 getDuration() const;
    bool getIsLike() const;
    bool getIsHistory() const;
    QUrl getMusicUrl() const;
    QString getMusicId() const;

    QString getLrcFilePath() const;

    void setMusicId(const QString &id);
    void insertMusicToDB() const;
private:
    // 解析元数据（同步方式，带超时）
    void parseMediaMetaMusic();
private:
    QString musicId;
    QString musicName;
    QString musicSinger;
    QString musicAlbumn;
    qint64 duration;
    bool isLike;
    bool isHistory;
    QUrl musicUrl;
};
#endif // QTMUSIC_H
