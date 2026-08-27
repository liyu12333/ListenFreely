/*#ifndef MUSICLIST_H
#define MUSICLIST_H
#include<qtmusic.h>
#include<QList>
#include<QUrl>
#include <QVector>
//管理所有的歌曲对应的Music对象
class MusicList
{
public:
    MusicList();
    void addMusicByUrl(const QList<QUrl>& musicurls);
private:
    QVector<QTMusic>musicList;
};
#endif // MUSICLIST_H
*/
#ifndef MUSICLIST_H
#define MUSICLIST_H
#include <QList>
#include <QUrl>
#include "qtmusic.h"
#include <QSet>

class MusicList
{
public:
    typedef typename QList<QTMusic>::iterator iterator;
    MusicList();
    // 批量添加音乐
    void addMusicByUrl(const QList<QUrl> &musicUrls);
    iterator findMusicById(const QString& musicId);

    iterator begin();
    iterator end();
    // 获取所有音乐
    QList<QTMusic> getMusicList() const;
    // 清空列表
    void clear();
    // 按索引获取
    QTMusic getMusicAt(int index) const;
    // 获取数量
    int size() const;

    void writeToDB();
    void readFromDB();

private:
    QList<QTMusic> musicList;
     QSet<QString> musicPaths;   // 用于快速去重，存储已加载歌曲的本地路径
};
#endif // MUSICLIST_H








