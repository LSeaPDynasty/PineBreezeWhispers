#pragma once

#include <QWidget>

class QPushButton;
class QSlider;
class QLabel;

class NowPlayingWidget : public QWidget
{
    Q_OBJECT
public:
    explicit NowPlayingWidget(QWidget *parent = nullptr);

    void setSongTitle(const QString &title);
    void setPosition(qint64 ms);
    void setDuration(qint64 ms);
    void setPlaying(bool playing);

signals:
    void playPauseRequested();
    void prevRequested();
    void nextRequested();
    void positionRequested(qint64 ms);
    void showLyricsRequested();

private:
    QPushButton *m_prevBtn;
    QPushButton *m_playPauseBtn;
    QPushButton *m_nextBtn;
    QPushButton *m_showLyricsBtn;
    QLabel *m_titleLabel;
    QSlider *m_progress;
    QLabel *m_timeLabel;
};