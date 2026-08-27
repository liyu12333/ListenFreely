#include "music.h"
#include "ui_music.h"
#include <QMouseEvent>
#include <QDebug>
#include <QGraphicsDropShadowEffect>
#include <QDir>
#include <QResource>
#include <QJsonObject>
#include <QJsonArray>
#include <QFileDialog>
#include "musiclist.h"
#include "commonpage.h"
#include <QMediaMetaData>
#include <QMessageBox>
#include <QSqlError>

// ============================================================================
// 构造与析构
// ============================================================================

music::music(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::music)
    , curPlayMusicIndex(-1)
{
    ui->setupUi(this);
    initSQLite();        // 先初始化数据库连接和表
    initMusicList();     // 然后读取数据
    initui();            // 再初始化 UI（如果 UI 依赖数据，可以调整顺序）
}

music::~music()
{
    musicList.writeToDB();
    if (sqlite.isOpen()) {
        sqlite.close();
    }
    delete ui;
}

// ============================================================================
// 界面初始化
// ============================================================================

void music::initui()
{
    // ---------- 窗口外观 ----------
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground);

    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect(this);
    shadowEffect->setOffset(0, 0);
    shadowEffect->setColor("#000000");
    shadowEffect->setBlurRadius(20);
    this->setGraphicsEffect(shadowEffect);

    qDebug() << "LrcPage 图片资源存在？" << QFile::exists(":/A1/picture.png");

    // ---------- 歌词窗口 ----------
    lrcPage = new LrcPage(this);
    lrcPage->hide();

    lrcAnimation = new QPropertyAnimation(lrcPage, "geometry", this);
    lrcAnimation->setDuration(250);
    lrcAnimation->setStartValue(QRect(10, 10 + lrcPage->height(), lrcPage->width(), lrcPage->height()));
    lrcAnimation->setEndValue(QRect(10, 10, lrcPage->width(), lrcPage->height()));

    // ---------- 导航按钮 ----------
    ui->Rec->seticon(":/A1/Rec.png", "推荐", 0);
    ui->music_2->seticon(":/A1/music_2.png", "音乐馆", 1);
    ui->audio->seticon(":/A1/radio.png", "电台", 2);
    ui->like->seticon(":/A1/like.png", "我喜欢", 3);
    ui->local->seticon(":/A1/local.png", "本地下载", 4);
    ui->recent->seticon(":/A1/recent.png", "最近播放", 5);

    ui->local->showAnimal();
    ui->stackedWidget->setCurrentIndex(3);

    // ---------- 推荐页面 ----------
    srand(time(nullptr));
    ui->recMusicBox->initRecBoxUi(randomPiction(), 1);
    ui->supplyMusicBox->initRecBoxUi(randomPiction(), 2);

    // ---------- 通用页面 ----------
    ui->likePage->setMusicListType(PageType::LIKE_PAGE);
    ui->likePage->setCommonPageUI("我喜欢", ":/A1/");
    ui->localPage->setMusicListType(PageType::LOCAL_PAGE);
    ui->localPage->setCommonPageUI("本地音乐", ":/A1/");
    ui->recentPage->setMusicListType(PageType::HISTORY_PAGE);
    ui->recentPage->setCommonPageUI("最近播放", ":/A1/");

    currentPage = ui->localPage;
    // ---------- 音量控件 ----------
    volumeTool = new VolumeTool(this);

    // ---------- 播放器 ----------
    initPlayer();

    // 初始化按钮图标
    onPlaybackModeChanged(playlist->playbackMode());
    onPlayStateChanged();

}

// ============================================================================
// 工具函数
// ============================================================================

QJsonArray music::randomPiction()
{
    QVector<QString> vecImageName;
    vecImageName << "001.png" << "002.png" << "003.png" << "004.png" << "005.png"
                 << "006.png" << "007.png" << "008.png" << "009.png" << "010.png"
                 << "011.png" << "012.png" << "013.png" << "014.png" << "015.png"
                 << "016.png" << "017.png" << "018.png" << "019.png" << "020.png";
    std::random_shuffle(vecImageName.begin(), vecImageName.end());

    QJsonArray objArray;
    for (int i = 0; i < vecImageName.size(); ++i) {
        QJsonObject obj;
        obj.insert("path", ":/A1/" + vecImageName[i]);
        QString strText = QString("推荐-%1").arg(i, 3, 10, QChar('0'));
        obj.insert("text", strText);
        objArray.append(obj);
    }
    return objArray;
}

// ============================================================================
// 信号槽连接
// ============================================================================

void music::connectSignalAndSlots()
{
    connect(ui->Rec, &btForm::btClik, this, &music::onBtFormClick);
    connect(ui->music_2, &btForm::btClik, this, &music::onBtFormClick);
    connect(ui->audio, &btForm::btClik, this, &music::onBtFormClick);
    connect(ui->like, &btForm::btClik, this, &music::onBtFormClick);
    connect(ui->local, &btForm::btClik, this, &music::onBtFormClick);
    connect(ui->recent, &btForm::btClik, this, &music::onBtFormClick);

    connect(ui->likePage, &CommonPage::updateLikeMusic, this, &music::onUpdateLikeMusic);
    connect(ui->localPage, &CommonPage::updateLikeMusic, this, &music::onUpdateLikeMusic);
    connect(ui->recentPage, &CommonPage::updateLikeMusic, this, &music::onUpdateLikeMusic);

    connect(ui->play, &QPushButton::clicked, this, &music::onPlayClicked);
    connect(ui->playUp, &QPushButton::clicked, this, &music::onPlayUpClicked);
    connect(ui->playDown, &QPushButton::clicked, this, &music::onPlayDownClicked);
    connect(ui->playMode, &QPushButton::clicked, this, &music::onPlaybackModeClicked);

    connect(ui->localPage, &CommonPage::playAll, this, &music::onPlayAll);
    connect(ui->likePage, &CommonPage::playAll, this, &music::onPlayAll);
    connect(ui->recentPage, &CommonPage::playAll, this, &music::onPlayAll);

    connect(ui->likePage, &CommonPage::playMusicByIndex, this, &music::playMusicByIndex);
    connect(ui->localPage, &CommonPage::playMusicByIndex, this, &music::playMusicByIndex);
    connect(ui->recentPage, &CommonPage::playMusicByIndex, this, &music::playMusicByIndex);

    connect(playlist, &PlaylistManager::currentIndexChanged, this, &music::onCurrentIndexChanged);

    connect(volumeTool, &VolumeTool::setSilence, this, &music::setMusicSilence);
    connect(volumeTool, &VolumeTool::setMusicVolume, this, &music::setPlayerVolume);

    connect(ui->progressBar, &MusicSlider::setMusicSliderPosition, this, &music::onMusicSliderChanged);

    connect(player, &QMediaPlayer::metaDataChanged, this, [=]() {
        onMetaDataAvailableChanged(true);
    });

    connect(ui->lrcWord, &QPushButton::clicked, this, &music::onLrcWordClicked);
}

// ============================================================================
// 窗口控制
// ============================================================================

void music::on_pushButton_4_clicked()
{
    close();
}

// ============================================================================
// 导航栏切换
// ============================================================================

void music::onBtFormClick(int pageId)
{
    QList<btForm*> btFormList = this->findChildren<btForm*>();
    for (auto btForm : btFormList) {
        if (btForm->getPageId() == pageId) {
            btForm->showAnimal();
        } else {
            btForm->hideLineBox();
            btForm->clearBackground();
        }
    }
    ui->stackedWidget->setCurrentIndex(pageId);
    qDebug() << "切换页面" << pageId;
}

// ============================================================================
// 窗口拖拽
// ============================================================================

void music::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() == Qt::LeftButton) {
        move(event->globalPos() - dragPosition);
        return;
    }
    QWidget::mouseMoveEvent(event);
}

void music::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragPosition = event->globalPos() - geometry().topLeft();
        return;
    }
    QWidget::mousePressEvent(event);
}

// ============================================================================
// 音量控制
// ============================================================================

void music::on_volume_clicked()
{
    QPoint point = ui->volume->mapToGlobal(QPoint(0, 0));
    QPoint volumeLeftTop = point - QPoint(volumeTool->width() / 2, volumeTool->height());
    volumeLeftTop.setY(volumeLeftTop.y() + 30);
    volumeTool->move(volumeLeftTop);
    volumeTool->show();
}

// ============================================================================
// 添加本地音乐
// ============================================================================

void music::on_addLocal_clicked()
{
    QFileDialog fileDialog(this);
    fileDialog.setFileMode(QFileDialog::ExistingFiles);
    fileDialog.setNameFilter("音频文件 (*.mp3 *.wav *.flac *.ogg *.m4a)");

    if (fileDialog.exec() == QFileDialog::Accepted) {
        ui->stackedWidget->setCurrentIndex(4);
        QList<QUrl> urls = fileDialog.selectedUrls();
        musicList.addMusicByUrl(urls);
        ui->localPage->reFresh(musicList);
        ui->localPage->addMusicToPlayer(musicList, playlist);

        if (playlist->mediaCount() > 0) {
            playlist->setCurrentIndex(0);
        }
    }
}

// ============================================================================
// 更新“我喜欢”状态
// ============================================================================

void music::onUpdateLikeMusic(bool isLike, QString musicId)
{
    auto it = musicList.findMusicById(musicId);
    if (it != musicList.end()) {
        it->setIsLike(isLike);
    }
    ui->likePage->reFresh(musicList);
    ui->localPage->reFresh(musicList);
    ui->recentPage->reFresh(musicList);
}

// ============================================================================
// 播放器初始化
// ============================================================================

void music::initPlayer()
{
    audioOutput = new QAudioOutput(this);
    audioOutput->setVolume(0.2);

    player = new QMediaPlayer(this);
    player->setAudioOutput(audioOutput);

    playlist = new PlaylistManager(this);
    playlist->setPlaybackMode(Loop);

    connect(playlist, &PlaylistManager::currentIndexChanged, this, [=](int index) {
        if (index >= 0 && index < playlist->mediaCount()) {
            player->setSource(playlist->currentMedia());
            player->play();
        }
    });

    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            playlist->next();
        }
    });

    connect(player, &QMediaPlayer::playbackStateChanged, this, &music::onPlayStateChanged);
    connect(playlist, &PlaylistManager::playbackModeChanged, this, &music::onPlaybackModeChanged);

    connect(player, &QMediaPlayer::durationChanged, this, &music::onDurationChanged);
    connect(player, &QMediaPlayer::positionChanged, this, &music::onPositionChanged);

    connectSignalAndSlots();
}

// ============================================================================
// 播放控制
// ============================================================================

void music::onPlayClicked()
{
    qDebug() << "播放按钮点击，当前状态：" << player->playbackState();
    qDebug() << "播放列表歌曲数量：" << playlist->mediaCount();

    if (player->playbackState() == QMediaPlayer::PlayingState) {
        player->pause();
    } else if (player->playbackState() == QMediaPlayer::PausedState) {
        player->play();
    } else {
        if (playlist->mediaCount() > 0) {
            playlist->setCurrentIndex(0);
        }
    }
}

void music::onPlayUpClicked()
{
    playlist->previous();
}

void music::onPlayDownClicked()
{
    playlist->next();
}

// ============================================================================
// 播放模式切换
// ============================================================================

void music::onPlaybackModeClicked()
{
    PlaybackMode current = playlist->playbackMode();
    if (current == Loop) {
        playlist->setPlaybackMode(Random);
        ui->playMode->setToolTip("随机播放");
    } else if (current == Random) {
        playlist->setPlaybackMode(CurrentItemInLoop);
        ui->playMode->setToolTip("单曲循环");
    } else if (current == CurrentItemInLoop) {
        playlist->setPlaybackMode(Loop);
        ui->playMode->setToolTip("列表循环");
    }
}

void music::onPlaybackModeChanged(PlaybackMode mode)
{
    if (mode == Loop) {
        ui->playMode->setIcon(QIcon(":/A1/Recommend.png"));
    } else if (mode == Random) {
        ui->playMode->setIcon(QIcon(":/A1/SingleLoop.jpg"));
    } else if (mode == CurrentItemInLoop) {
        ui->playMode->setIcon(QIcon(":/A1/Loop.jpg"));
    }
}

// ============================================================================
// 播放状态变化
// ============================================================================

void music::onPlayStateChanged()
{
    qDebug() << "播放状态改变";
    if (player->playbackState() == QMediaPlayer::PlayingState) {
        ui->play->setIcon(QIcon(":/A1/Pause.png"));
    } else {
        ui->play->setIcon(QIcon(":/A1/play.png"));
    }
}

// ============================================================================
// 播放全部
// ============================================================================

void music::onPlayAll(PageType pageType)
{
    playlist->clear();
    CommonPage* targetPage = nullptr;
    int stackIndex = -1;

    if (pageType == LOCAL_PAGE) {
        targetPage = ui->localPage;
        stackIndex = 4;
    } else if (pageType == LIKE_PAGE) {
        targetPage = ui->likePage;
        stackIndex = 2;
    } else if (pageType == HISTORY_PAGE) {
        targetPage = ui->recentPage;
        stackIndex = 3;
    }

    if (targetPage) {
        targetPage->addMusicToPlayer(musicList, playlist);
        ui->stackedWidget->setCurrentIndex(stackIndex);
        if (playlist->mediaCount() > 0) {
            playlist->setCurrentIndex(0);
        }
    }
}

void music::playAllOfCommonPage(CommonPage* commonPage, int index)
{
    if (commonPage) {
        commonPage->addMusicToPlayer(musicList, playlist);
        ui->stackedWidget->setCurrentIndex(index);
        if (playlist->mediaCount() > 0) {
            playlist->setCurrentIndex(0);
        }
    }
}

// ============================================================================
// 双击播放
// ============================================================================

void music::playMusicByIndex(CommonPage* page, int index)
{
    if (!page) return;
    currentPage = page;
    playlist->clear();
    page->addMusicToPlayer(musicList, playlist);
    if (playlist->mediaCount() > 0) {
        if (index >= 0 && index < playlist->mediaCount())
            playlist->setCurrentIndex(index);
        else
            playlist->setCurrentIndex(0);
    }
}

// ============================================================================
// 播放列表索引变化 -> 标记历史
// ============================================================================

void music::onCurrentIndexChanged(int index)
{
    curPlayMusicIndex = index;
    if (!currentPage) return;

    QString musicId = currentPage->getMusicIdByIndex(index);
    if (musicId.isEmpty()) return;

    auto it = musicList.findMusicById(musicId);
    if (it != musicList.end()) {
        it->setIsHistory(true);
        ui->recentPage->reFresh(musicList);
    }
}

// ============================================================================
// 音量控制
// ============================================================================

void music::setMusicSilence(bool isMuted)
{
    audioOutput->setMuted(isMuted);
}

void music::setPlayerVolume(int volume)
{
    if (audioOutput) {
        double normalized = qBound(0.0, volume / 100.0, 1.0);
        audioOutput->setVolume(normalized);
        qDebug() << "音量设置为：" << normalized;
    }
}

// ============================================================================
// 时间与进度条
// ============================================================================

void music::onDurationChanged(qint64 duration)
{
    int totalSec = duration / 1000;
    int min = totalSec / 60;
    int sec = totalSec % 60;
    ui->totalTime->setText(QString("%1:%2")
                               .arg(min, 2, 10, QChar('0'))
                               .arg(sec, 2, 10, QChar('0')));
}

void music::onPositionChanged(qint64 position)
{
    // 更新时间显示
    int totalSec = position / 1000;
    int min = totalSec / 60;
    int sec = totalSec % 60;
    ui->currentTime->setText(QString("%1:%2")
                                 .arg(min, 2, 10, QChar('0'))
                                 .arg(sec, 2, 10, QChar('0')));

    // 更新进度条（使用比例 0.0~1.0）
    qint64 total = player->duration();
    if (total > 0) {
        float ratio = static_cast<float>(position) / total;
        ui->progressBar->setStep(ratio);
    }

    // 更新歌词
    if (playlist->currentIndex() >= 0) {
        lrcPage->showLrcWord(position);
    }
}

// ★★★★★ 修复后的 onMusicSliderChanged ★★★★★
void music::onMusicSliderChanged(float value)
{
    qint64 total = player->duration();
    qint64 newPos = static_cast<qint64>(total * value);

    // 更新时间显示
    ui->currentTime->setText(
        QString("%1:%2")
            .arg(newPos / 1000 / 60, 2, 10, QChar('0'))
            .arg(newPos / 1000 % 60, 2, 10, QChar('0'))
        );

    // 同步更新进度条位置（让滑块跟随鼠标）
    ui->progressBar->setStep(value);

    // 跳转播放位置
    player->setPosition(newPos);
}

// ============================================================================
// 元数据
// ============================================================================

void music::onMetaDataAvailableChanged(bool available)
{
    if (!available) return;
    qDebug() << "歌曲切换，元数据更新";

    QMediaMetaData meta = player->metaData();

    QString singer;
    QVariant authorVariant = meta.value(QMediaMetaData::Author);
    if (!authorVariant.isValid() || authorVariant.toString().isEmpty())
        authorVariant = meta.value(QMediaMetaData::ContributingArtist);
    if (!authorVariant.isValid() || authorVariant.toString().isEmpty())
        authorVariant = meta.value(QMediaMetaData::AlbumArtist);
    if (authorVariant.isValid()) {
        if (authorVariant.canConvert<QStringList>())
            singer = authorVariant.toStringList().join(", ");
        else
            singer = authorVariant.toString();
    }

    QString musicName;
    QVariant titleVariant = meta.value(QMediaMetaData::Title);
    if (titleVariant.isValid())
        musicName = titleVariant.toString();

    if (musicName.isEmpty() || singer.isEmpty()) {
        if (currentPage && curPlayMusicIndex >= 0) {
            QString musicId = currentPage->getMusicIdByIndex(curPlayMusicIndex);
            if (!musicId.isEmpty()) {
                auto it = musicList.findMusicById(musicId);
                if (it != musicList.end()) {
                    if (musicName.isEmpty()) musicName = it->getMusicName();
                    if (singer.isEmpty()) singer = it->getMusicSinger();
                    QString lrcPath = it->getLrcFilePath();
                    qDebug() << "歌词文件路径：" << lrcPath;
                    if (!lrcPath.isEmpty()) {
                        lrcPage->parseLrc(lrcPath);
                        qDebug() << "歌词解析调用完成";
                    } else {
                        lrcPage->parseLrc("");
                        qDebug() << "歌词路径为空！";
                    }
                }
            }
        }
    }

    ui->musicName->setText(musicName);
    ui->musicSinger->setText(singer);
    qDebug() << "UI 更新 - 歌曲名:" << musicName << "歌手:" << singer;

    QVariant coverVariant = meta.value(QMediaMetaData::ThumbnailImage);
    if (coverVariant.isValid() && coverVariant.canConvert<QImage>()) {
        QImage image = coverVariant.value<QImage>();
        QPixmap pixmap = QPixmap::fromImage(image);
        QSize labelSize = ui->musicCover->size();
        if (labelSize.width() > 0 && labelSize.height() > 0) {
            pixmap = pixmap.scaled(labelSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }
        ui->musicCover->setPixmap(pixmap);
        ui->musicCover->setScaledContents(false);
    } else {
        qDebug() << "歌曲没有封面图片";
    }

    QString musicId = currentPage->getMusicIdByIndex(curPlayMusicIndex);
    auto it = musicList.findMusicById(musicId);
    if (it != musicList.end()) {
        lrcPage->parseLrc(it->getLrcFilePath());
    }
}

// ============================================================================
// 歌词窗口
// ============================================================================

void music::onLrcWordClicked()
{
    lrcPage->show();
    lrcAnimation->start();
}

void music::initSQLite()
{
    sqlite = QSqlDatabase::addDatabase("QSQLITE");
    sqlite.setDatabaseName("QQMusic.db");

    if (!sqlite.open()) {
        QMessageBox::critical(this, "打开数据库失败", sqlite.lastError().text());
        return;
    }

    qDebug() << "SQLite连接成功！";

    QString sql = R"(
        CREATE TABLE IF NOT EXISTS musicInfo (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            musicId VARCHAR(200) UNIQUE,
            musicName VARCHAR(50),
            musicSinger VARCHAR(50),
            albumName VARCHAR(50),
            duration BIGINT,
            musicUrl VARCHAR(256),
            isLike INTEGER,
            isHistory INTEGER
        )
    )";

    QSqlQuery query;
    if (!query.exec(sql)) {
        QMessageBox::critical(this, "创建表失败", query.lastError().text());
        return;
    }

    qDebug() << "musicInfo 表创建成功！";
}

// music.cpp
void music::initMusicList()
{
    // 1. 从数据库读取歌曲信息
    musicList.readFromDB();

    // 2. 更新三个 CommonPage 页面
    ui->likePage->setMusicListType(PageType::LIKE_PAGE);
    ui->likePage->reFresh(musicList);

    ui->localPage->setMusicListType(PageType::LOCAL_PAGE);
    ui->localPage->reFresh(musicList);

    ui->recentPage->setMusicListType(PageType::HISTORY_PAGE);
    ui->recentPage->reFresh(musicList);

    qDebug() << "数据库数据已加载到页面";
}










