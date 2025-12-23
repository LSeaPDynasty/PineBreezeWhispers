#pragma once
#include <QObject>

class QWidget;
class QListWidget;
class NowPlayingWidget;
class QLineEdit;
class QPushButton;

class ThemeController : public QObject
{
    Q_OBJECT
public:
    explicit ThemeController(QWidget *central,
                             QListWidget *nav,
                             NowPlayingWidget *player,
                             QLineEdit *lyricsInput,
                             QPushButton *downloadBtn,
                             QObject *parent = nullptr);

    void applyTheme();

private:
    QWidget *m_central;
    QListWidget *m_nav;
    NowPlayingWidget *m_player;
    QLineEdit *m_lyricsInput;
    QPushButton *m_downloadBtn;
};