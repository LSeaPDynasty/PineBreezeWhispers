#pragma once

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QListWidget;
class QStackedWidget;
class QPushButton;
class QSlider;
class QLabel;
class LocalMusicWidget;
class ThemeWidget;
class NowPlayingWidget;
class NavigationController;
class LyricsDownloader;
class ThemeController;
class QLineEdit;
class SongPageWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onNavItemChanged(int currentRow);
    void onPlayPauseToggled();

    void onPlayerPositionChanged(qint64 ms);
    void onPlayerDurationChanged(qint64 ms);
    void onPlayerStateChanged(bool playing);
    void onCurrentTrackChanged(const QString &path);

    void onPrevClicked();
    void onNextClicked();

    void onShowSongPageRequested();

private:
    void buildUi();
    QListWidget *m_navList;
    QStackedWidget *m_stack;
    LocalMusicWidget *m_localWidget;
    ThemeWidget *m_themeWidget;
    NowPlayingWidget *m_playerWidget;
    SongPageWidget *m_songPage;

    QLineEdit *m_lyricsInput;
    QPushButton *m_downloadBtn;

    NavigationController *m_navController = nullptr;
    LyricsDownloader *m_lyricsDownloader = nullptr;
    ThemeController *m_themeController = nullptr;
};
