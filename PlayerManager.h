#pragma once

#include <QObject>
#include <QString>

class QMediaPlayer;
class QAudioOutput;

class PlayerManager : public QObject
{
    Q_OBJECT
public:
    static PlayerManager &instance();
    void setSource(const QString &localFilePath);
    QString currentSource() const;
    void play();
    void pause();
    void stop();
    void setPosition(qint64 ms);
    qint64 position() const;
    qint64 duration() const;
    bool isPlaying() const;

    void playNext();
    void playPrevious();

signals:
    void positionChanged(qint64 ms);
    void durationChanged(qint64 ms);
    void stateChanged(bool playing);
    void currentTrackChanged(const QString &localFilePath);

private:
    explicit PlayerManager(QObject *parent = nullptr);
    QMediaPlayer *m_player;
    QAudioOutput *m_audio;
    QString m_currentSource;
    int m_currentIndex = -1;
};
