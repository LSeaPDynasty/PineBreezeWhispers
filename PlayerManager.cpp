#include "PlayerManager.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>
#include "MusicManager.h"

PlayerManager::PlayerManager(QObject *parent)
    : QObject(parent),
      m_player(new QMediaPlayer(this)),
      m_audio(new QAudioOutput(this))
{
    m_player->setAudioOutput(m_audio);

    connect(m_player, &QMediaPlayer::positionChanged, this, [&](qint64 p){
        emit positionChanged(p);
    });
    connect(m_player, &QMediaPlayer::durationChanged, this, [&](qint64 d){
        emit durationChanged(d);
    });
#if QT_VERSION >= QT_VERSION_CHECK(6,0,0)
    connect(m_player, &QMediaPlayer::playbackStateChanged, this, [&](QMediaPlayer::PlaybackState st){
        emit stateChanged(st == QMediaPlayer::PlayingState);
    });
#else
    connect(m_player, QOverload<QMediaPlayer::State>::of(&QMediaPlayer::stateChanged), this, [&](QMediaPlayer::State st){
        emit stateChanged(st == QMediaPlayer::PlayingState);
    });
#endif
}

PlayerManager &PlayerManager::instance()
{
    static PlayerManager inst;
    return inst;
}

void PlayerManager::setSource(const QString &localFilePath)
{
    if (localFilePath.isEmpty()) return;
    m_currentSource = localFilePath;
    const QStringList tracks = MusicManager::instance().tracks();
    m_currentIndex = tracks.indexOf(localFilePath);
    m_player->setSource(QUrl::fromLocalFile(localFilePath));
    emit currentTrackChanged(localFilePath);
}

QString PlayerManager::currentSource() const
{
    return m_currentSource;
}

void PlayerManager::play()
{
    m_player->play();
}

void PlayerManager::pause()
{
    m_player->pause();
}

void PlayerManager::stop()
{
    m_player->stop();
}

void PlayerManager::setPosition(qint64 ms)
{
    m_player->setPosition(ms);
}

qint64 PlayerManager::position() const
{
    return m_player->position();
}

qint64 PlayerManager::duration() const
{
    return m_player->duration();
}

bool PlayerManager::isPlaying() const
{
#if QT_VERSION >= QT_VERSION_CHECK(6,0,0)
    return m_player->playbackState() == QMediaPlayer::PlayingState;
#else
    return m_player->state() == QMediaPlayer::PlayingState;
#endif
}

void PlayerManager::playNext()
{
    QStringList tracks = MusicManager::instance().tracks();
    if (tracks.isEmpty()) return;
    if (m_currentIndex < 0) {
        m_currentIndex = 0;
    } else {
        m_currentIndex = (m_currentIndex + 1) % tracks.size();
    }
    setSource(tracks.at(m_currentIndex));
    play();
}

void PlayerManager::playPrevious()
{
    QStringList tracks = MusicManager::instance().tracks();
    if (tracks.isEmpty()) return;
    if (m_currentIndex < 0) {
        m_currentIndex = 0;
    } else {
        m_currentIndex = (m_currentIndex - 1 + tracks.size()) % tracks.size();
    }
    setSource(tracks.at(m_currentIndex));
    play();
}
