# ListenFreely 🎵

一个基于 Qt6 的轻量级桌面音乐播放器，支持本地音乐加载、播放控制、歌词同步、播放列表管理、歌曲收藏与历史记录等功能。


## ✨ 核心功能

- 🎵 **音乐加载**：支持批量导入 `.mp3` / `.wav` / `.flac` / `.ogg` 等常见音频格式
- ▶️ **播放控制**：播放 / 暂停 / 上一曲 / 下一曲 / 进度拖拽 / 音量调节 / 静音
- 🔁 **播放模式**：列表循环 / 单曲循环 / 随机播放
- 📝 **歌词同步**：自动加载同目录下的 `.lrc` 歌词文件，实时高亮显示当前歌词行
- ❤️ **歌曲收藏**：标记“我喜欢”的歌曲，数据永久保存
- 🕒 **历史记录**：自动记录播放历史，在“最近播放”页面展示
- 🗄️ **数据持久化**：使用 SQLite 存储歌曲信息、收藏状态与播放历史
- 🎨 **界面美观**：无边框窗口、圆角阴影、QSS 样式表美化


## 🛠️ 技术栈

| 类别 | 技术 |
| :--- | :--- |
| 开发框架 | Qt 6.8.3 (Widgets / Multimedia) |
| 构建工具 | CMake 3.19+ |
| 编译器 | MinGW 64-bit |
| 数据库 | SQLite (QSqlDatabase) |
| 版本控制 | Git |


## 🔧 技术亮点

### 1️⃣ Qt6 多媒体模块适配

Qt6 移除了 `QMediaPlaylist` 类，本项目通过自行实现的 `PlaylistManager` 类进行替代，支持列表循环、随机播放、单曲循环三种模式：

```cpp
void PlaylistManager::next()
{
    switch (mode) {
    case Loop:
        currentIdx = (currentIdx + 1) % mediaList.size();
        break;
    case Random:
        currentIdx = QRandomGenerator::global()->bounded(mediaList.size());
        break;
    case CurrentItemInLoop:
        break;  // 索引不变
    }
    emit currentIndexChanged(currentIdx);
}
