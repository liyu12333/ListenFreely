/*#include "musiclist.h"
#include<QMimeDatabase>
MusicList::MusicList()
{

}

void MusicList::addMusicByUrl(const QList<QUrl> &musicUrls)
{
    //将所有的音乐放置到musicList
    for(auto e:musicUrls)
    {
        //如果musicUrl是一个有效的歌曲文件，再将其添加到歌曲列表中
        //检测歌曲文件的MIME类型
        QMimeDatabase mimeDB;
        QMimeType mimeType=mimeDB.mimeTypeForName(e.toLocalFile());
        QString mime=mimeType.name();

        //mime 和 audio/mepg(表示mp3文件) wav audio/flac(:无损音乐)   audio/
        if(mime !="audio/mepg:mp3"||mime=="audio.flac"||mime=="audio/wav")
        {
            //需要将url创建一个Music对象，添加到musicList中
            QTMusic music(e);
            musicList.push_back(music);
        }
    }
}*/
#include "musiclist.h"
#include <QMimeDatabase>
#include <QMimeType>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
MusicList::MusicList()
{
}
void MusicList::addMusicByUrl(const QList<QUrl> &musicUrls)
{
    QMimeDatabase mimeDB;

    for (const QUrl &url : musicUrls) {
        QString localPath = url.toLocalFile();
        if (localPath.isEmpty()) {
            qWarning() << "MusicList: invalid URL (not a local file):" << url.toString();
            continue;
        }

        // ★★★ 去重检查：如果路径已存在，跳过该歌曲 ★★★
        if (musicPaths.contains(localPath)) {
            qDebug() << "MusicList: 歌曲已存在，跳过：" << localPath;
            continue;
        }

        // 检测 MIME 类型
        QMimeType mimeType = mimeDB.mimeTypeForFile(localPath);
        QString mime = mimeType.name();

        if (mime.startsWith("audio/")) {
            // 创建 QTMusic 对象并解析元数据
            QTMusic music(url);
            musicList.push_back(music);

            // ★★★ 将路径加入去重集合 ★★★
            musicPaths.insert(localPath);

            qDebug() << "MusicList: added music:" << music.getMusicName();
        } else {
            qDebug() << "MusicList: skipped non-audio file:" << localPath << "mime:" << mime;
        }
    }
}
MusicList::iterator MusicList::findMusicById(const QString &musicId)
{
    for (MusicList::iterator it = begin(); it != end(); ++it)
    {
        if (it->getMusicId() == musicId)
        {
            return it;
        }
    }

    return end();
}
QList<QTMusic> MusicList::getMusicList() const
{
    return musicList;
}
void MusicList::clear()
{
    musicList.clear();
}
QTMusic MusicList::getMusicAt(int index) const
{
    if (index >= 0 && index < musicList.size()) {
        return musicList.at(index);
    }
    return QTMusic(); // 返回默认构造的空对象
}
int MusicList::size() const
{
    return musicList.size();
}

MusicList::iterator MusicList::begin()
{
     return musicList.begin();
}
MusicList::iterator MusicList::end()
{
    return musicList.end();
}

void MusicList::writeToDB()
{
    for (const auto& music : musicList) {
        music.insertMusicToDB();
    }
}

void MusicList::readFromDB()
{
    QString sql = "SELECT musicId, musicName, musicSinger, albumName, "
                  "duration, musicUrl, isLike, isHistory FROM musicInfo";
    QSqlQuery query;
    if (!query.exec(sql)) {
        qDebug() << "数据库查询失败：" << query.lastError().text();
        return;
    }

    while (query.next()) {
        QTMusic music;
        music.setMusicId(query.value(0).toString());
        music.setMusicName(query.value(1).toString());
        music.setMusicSinger(query.value(2).toString());
        music.setMusicAlbumn(query.value(3).toString());
        music.setDuration(query.value(4).toLongLong());
        music.setMusicUrl(QUrl::fromLocalFile(query.value(5).toString()));
        music.setIsLike(query.value(6).toBool());
        music.setIsHistory(query.value(7).toBool());

        musicList.push_back(music);

        // ★★★ 将恢复的歌曲路径也加入去重集合 ★★★
        QString path = music.getMusicUrl().toLocalFile();
        if (!path.isEmpty()) {
            musicPaths.insert(path);
        }
    }

    qDebug() << "从数据库读取了" << musicList.size() << "首歌曲";
}
















