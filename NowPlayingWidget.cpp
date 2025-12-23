#include "NowPlayingWidget.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QSlider>

NowPlayingWidget::NowPlayingWidget(QWidget *parent)
    : QWidget(parent)
{
    QHBoxLayout *lay = new QHBoxLayout(this);
    lay->setContentsMargins(8,6,8,6);

    m_prevBtn = new QPushButton("⏮");
    m_prevBtn->setFixedSize(36,36);
    m_prevBtn->setFlat(true);
    lay->addWidget(m_prevBtn);

    m_playPauseBtn = new QPushButton("▶");
    m_playPauseBtn->setFixedSize(44,44);
    lay->addWidget(m_playPauseBtn);

    m_nextBtn = new QPushButton("⏭");
    m_nextBtn->setFixedSize(36,36);
    m_nextBtn->setFlat(true);
    lay->addWidget(m_nextBtn);

    m_showLyricsBtn = new QPushButton("歌词");
    m_showLyricsBtn->setFixedSize(48,28);
    m_showLyricsBtn->setFlat(true);
    lay->addWidget(m_showLyricsBtn);

    m_titleLabel = new QLabel("—");
    m_titleLabel->setStyleSheet("font-weight:600; margin-left:8px;");
    lay->addWidget(m_titleLabel);

    lay->addStretch();

    m_progress = new QSlider(Qt::Horizontal);
    m_progress->setRange(0, 1000);
    m_progress->setFixedWidth(360);
    lay->addWidget(m_progress);

    m_timeLabel = new QLabel("00:00 / 00:00");
    m_timeLabel->setStyleSheet("color:#666666; margin-left:8px;");
    lay->addWidget(m_timeLabel);

    connect(m_playPauseBtn, &QPushButton::clicked, this, &NowPlayingWidget::playPauseRequested);
    connect(m_prevBtn, &QPushButton::clicked, this, &NowPlayingWidget::prevRequested);
    connect(m_nextBtn, &QPushButton::clicked, this, &NowPlayingWidget::nextRequested);
    connect(m_showLyricsBtn, &QPushButton::clicked, this, &NowPlayingWidget::showLyricsRequested);

    // 拖动进度条
    connect(m_progress, &QSlider::sliderMoved, this, [this](int val){
        emit positionRequested(static_cast<qint64>(val));
    });
}

void NowPlayingWidget::setSongTitle(const QString &title)
{
    m_titleLabel->setText(title.isEmpty() ? QStringLiteral("—") : title);
}

void NowPlayingWidget::setPosition(qint64 ms)
{
    m_progress->blockSignals(true);
    m_progress->setValue(static_cast<int>(ms));
    m_progress->blockSignals(false);

    auto fmt = [](qint64 msec){
        int s = static_cast<int>(msec/1000);
        int m = s/60;
        int ss = s%60;
        return QString::asprintf("%02d:%02d", m, ss);
    };
    QString durStr = m_timeLabel->text().split(" / ").value(1, "00:00");
    m_timeLabel->setText(QString("%1 / %2").arg(fmt(ms)).arg(durStr));
}

void NowPlayingWidget::setDuration(qint64 ms)
{
    m_progress->setRange(0, static_cast<int>(ms));
    auto fmt = [](qint64 msec){
        int s = static_cast<int>(msec/1000);
        int m = s/60;
        int ss = s%60;
        return QString::asprintf("%02d:%02d", m, ss);
    };
    QString posStr = m_timeLabel->text().split(" / ").value(0, "00:00");
    m_timeLabel->setText(QString("%1 / %2").arg(posStr).arg(fmt(ms)));
}

void NowPlayingWidget::setPlaying(bool playing)
{
    m_playPauseBtn->setText(playing ? "⏸" : "▶");
}
