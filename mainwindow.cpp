#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "LocalMusicWidget.h"
#include "PlayerManager.h"
#include "ThemeWidget.h"
#include "ThemeManager.h"
#include "NowPlayingWidget.h"
#include "NavigationController.h"
#include "LyricsDownloader.h"
#include "ThemeController.h"
#include "SongPageWidget.h"

#include <QListWidget>
#include <QStackedWidget>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QStyle>
#include <QSpacerItem>
#include <QListWidgetItem>
#include <QFrame>
#include <QLineEdit>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    buildUi();
}

MainWindow::~MainWindow() = default;

void MainWindow::buildUi()
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    setWindowTitle(QStringLiteral("松风低语"));

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->setContentsMargins(0,0,0,0);
    central->setLayout(mainLayout);

    m_navList = new QListWidget;
    m_navList->setFixedWidth(220);
    m_navList->setFrameShape(QFrame::NoFrame);
    m_navList->setSpacing(10);

    QListWidgetItem *itPlay = new QListWidgetItem("  欢迎页");
    QListWidgetItem *itLocal = new QListWidgetItem("  本地音乐");
    QListWidgetItem *itLyrics = new QListWidgetItem("  下载歌词");
    QListWidgetItem *itTheme = new QListWidgetItem("  主题");
    m_navList->addItem(itPlay);
    m_navList->addItem(itLocal);
    m_navList->addItem(itLyrics);
    m_navList->addItem(itTheme);
    m_navList->setCurrentRow(0);

    mainLayout->addWidget(m_navList);

    QWidget *rightArea = new QWidget;
    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->setContentsMargins(12,12,12,12);
    rightArea->setLayout(rightLayout);
    mainLayout->addWidget(rightArea);

    m_stack = new QStackedWidget;
    m_stack->setStyleSheet("background: transparent;");

    QWidget *welcomePage = new QWidget;
    QVBoxLayout *welcomeLayout = new QVBoxLayout;
    welcomePage->setLayout(welcomeLayout);
    QLabel *welcomeTitle = new QLabel(QStringLiteral("欢迎使用 松风低语"));
    welcomeTitle->setStyleSheet("font-size:20px; color:#222222; font-weight:700;");
    welcomeTitle->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    QLabel *welcomeText = new QLabel(QStringLiteral("欢迎来到松风低语——一个轻量的音乐与歌词管理播放器。\n\n"
                                                   "• 可导入本地音乐并保存到应用目录\n"
                                                   "• 支持在线下载并关联 LRC 歌词\n"
                                                   "• 在播放器中点击“歌词”可查看同步歌词\n\n"
                                                   "开始使用：左侧选择 “本地音乐” 导入曲目，或前往 “下载歌词” 页面。"));
    welcomeText->setWordWrap(true);
    welcomeText->setStyleSheet("color:#555555; font-size:13px;");
    welcomeLayout->addWidget(welcomeTitle);
    welcomeLayout->addSpacing(8);
    welcomeLayout->addWidget(welcomeText);
    welcomeLayout->addStretch();
    m_stack->addWidget(welcomePage);

    m_localWidget = new LocalMusicWidget;
    m_stack->addWidget(m_localWidget);

    QWidget *lyricsPage = new QWidget;
    QVBoxLayout *lyricsLayout = new QVBoxLayout;
    lyricsPage->setLayout(lyricsLayout);
    QLabel *lyricsHeader = new QLabel("下载歌词");
    lyricsHeader->setStyleSheet("font-size:18px; color:#222222;");
    QLabel *lyricsDesc = new QLabel("在此输入歌曲信息或 URL，点击下载歌词（功能待实现）");
    lyricsDesc->setStyleSheet("color:#666666;");
    m_lyricsInput = new QLineEdit;
    m_lyricsInput->setPlaceholderText("请输入歌词 URL 或歌曲信息");
    m_downloadBtn = new QPushButton("下载歌词（占位）");
    m_downloadBtn->setFixedWidth(160);
    lyricsLayout->addWidget(lyricsHeader);
    lyricsLayout->addSpacing(6);
    lyricsLayout->addWidget(lyricsDesc);
    lyricsLayout->addSpacing(8);
    lyricsLayout->addWidget(m_lyricsInput);
    lyricsLayout->addSpacing(12);
    lyricsLayout->addWidget(m_downloadBtn);
    lyricsLayout->addStretch();
    m_stack->addWidget(lyricsPage);

    m_themeWidget = new ThemeWidget;
    m_stack->addWidget(m_themeWidget);

    m_songPage = new SongPageWidget;
    m_stack->addWidget(m_songPage);

    rightLayout->addWidget(m_stack);

    m_playerWidget = new NowPlayingWidget;
    rightLayout->addWidget(m_playerWidget);

    connect(m_navList, &QListWidget::currentRowChanged, this, &MainWindow::onNavItemChanged);

    connect(m_playerWidget, &NowPlayingWidget::playPauseRequested, this, &MainWindow::onPlayPauseToggled);
    connect(m_playerWidget, &NowPlayingWidget::prevRequested, this, &MainWindow::onPrevClicked);
    connect(m_playerWidget, &NowPlayingWidget::nextRequested, this, &MainWindow::onNextClicked);
    connect(m_playerWidget, &NowPlayingWidget::positionRequested, [](qint64 ms){
        PlayerManager::instance().setPosition(ms);
    });
    connect(m_playerWidget, &NowPlayingWidget::showLyricsRequested, this, &MainWindow::onShowSongPageRequested);

    connect(&PlayerManager::instance(), &PlayerManager::positionChanged, m_playerWidget, &NowPlayingWidget::setPosition);
    connect(&PlayerManager::instance(), &PlayerManager::durationChanged, m_playerWidget, &NowPlayingWidget::setDuration);
    connect(&PlayerManager::instance(), &PlayerManager::stateChanged, m_playerWidget, &NowPlayingWidget::setPlaying);
    connect(&PlayerManager::instance(), &PlayerManager::currentTrackChanged, this, &MainWindow::onCurrentTrackChanged);

    connect(&PlayerManager::instance(), &PlayerManager::positionChanged, this, &MainWindow::onPlayerPositionChanged);
    connect(&PlayerManager::instance(), &PlayerManager::durationChanged, this, &MainWindow::onPlayerDurationChanged);
    connect(&PlayerManager::instance(), &PlayerManager::stateChanged, this, &MainWindow::onPlayerStateChanged);

    auto applyGlobalTheme = [=]() {
        QColor winBg = ThemeManager::instance().windowBackgroundColor();
        QColor compBg = ThemeManager::instance().componentBackgroundColor();
        QColor fg = ThemeManager::instance().fontColor();
        double opa = ThemeManager::instance().componentOpacity();
        int fsz = ThemeManager::instance().fontSize();

        QString winRgba = QString("rgba(%1,%2,%3,255)").arg(winBg.red()).arg(winBg.green()).arg(winBg.blue());
        QString compRgba = QString("rgba(%1,%2,%3,%4)").arg(compBg.red()).arg(compBg.green()).arg(compBg.blue()).arg(int(opa*255));

        central->setStyleSheet(QString("background:%1;").arg(winRgba));

        m_navList->setStyleSheet(QString("QListWidget { background:%1; color:%2; padding:12px; }"
                                         "QListWidget::item { height:46px; padding-left:10px; }"
                                         "QListWidget::item:selected { background: rgba(0,0,0,0.04); border-radius:6px; }")
                                 .arg(compRgba).arg(fg.name()));

        if (m_playerWidget) {
            m_playerWidget->setStyleSheet(QString("background:%1; border-top:1px solid rgba(0,0,0,0.04);").arg(compRgba));
        }

        if (m_lyricsInput) {
            QString rgbaComp = QString("rgba(%1,%2,%3,%4)").arg(compBg.red()).arg(compBg.green()).arg(compBg.blue()).arg(int(opa*255));
            QString lineStyle = QString("QLineEdit { background:%1; color:%2; font-size:%3pt; padding:6px; border:1px solid #cccccc; border-radius:4px; }")
                                    .arg(rgbaComp).arg(fg.name()).arg(fsz);
            m_lyricsInput->setStyleSheet(lineStyle);
        }
        if (m_downloadBtn) {
            QString rgbaComp = QString("rgba(%1,%2,%3,%4)").arg(compBg.red()).arg(compBg.green()).arg(compBg.blue()).arg(int(opa*255));
            QString btnStyle = QString("QPushButton { background:%1; color:%2; font-size:%3pt; padding:6px 10px; border-radius:4px; }")
                                    .arg(rgbaComp).arg(fg.name()).arg(fsz);
            m_downloadBtn->setStyleSheet(btnStyle);
        }
    };

    applyGlobalTheme();
    connect(&ThemeManager::instance(), &ThemeManager::themeChanged, this, applyGlobalTheme);

    m_navController = new NavigationController(m_navList, m_stack, this);
    m_lyricsDownloader = new LyricsDownloader(m_lyricsInput, m_downloadBtn, this);
    m_themeController = new ThemeController(central, m_navList, m_playerWidget, m_lyricsInput, m_downloadBtn, this);
}

void MainWindow::onNavItemChanged(int currentRow)
{
    if (currentRow >=0 && currentRow < m_stack->count()) {
        m_stack->setCurrentIndex(currentRow);
    }
}

void MainWindow::onPlayerPositionChanged(qint64 ms)
{
    if (m_playerWidget) m_playerWidget->setPosition(ms);
}

void MainWindow::onPlayerDurationChanged(qint64 ms)
{
    if (m_playerWidget) m_playerWidget->setDuration(ms);
}

void MainWindow::onPlayerStateChanged(bool playing)
{
    if (m_playerWidget) m_playerWidget->setPlaying(playing);
}

void MainWindow::onCurrentTrackChanged(const QString &path)
{
    QString title = QFileInfo(path).fileName();
    if (m_playerWidget) m_playerWidget->setSongTitle(title);
}

void MainWindow::onPrevClicked()
{
    PlayerManager::instance().playPrevious();
}

void MainWindow::onNextClicked()
{
    PlayerManager::instance().playNext();
}

void MainWindow::onPlayPauseToggled()
{
    if (PlayerManager::instance().isPlaying()) {
        PlayerManager::instance().pause();
    } else {
        PlayerManager::instance().play();
    }
}

// 新增槽：当 NowPlayingWidget 请求显示歌曲界面时调用
void MainWindow::onShowSongPageRequested()
{
    QString current = PlayerManager::instance().currentSource();
    if (current.isEmpty()) {
        // 没有当前曲目，切到本地音乐页或者提示
        m_stack->setCurrentWidget(m_localWidget);
        return;
    }
    if (m_songPage) {
        m_songPage->setTrackPath(current);
        // 切换到歌曲详情页（刚添加到堆栈末尾）
        int idx = m_stack->indexOf(m_songPage);
        if (idx >= 0) m_stack->setCurrentIndex(idx);
    }
}
