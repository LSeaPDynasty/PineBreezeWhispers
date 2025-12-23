#pragma once

#include <QObject>
#include <QStringList>

class MusicManager : public QObject
{
    Q_OBJECT
public:
    static MusicManager &instance();

    QStringList tracks() const;
    void addTracks(const QStringList &paths);
    void setLyricsForTrack(const QString &trackPath, const QString &lrcPath);
    QString lyricsForTrack(const QString &trackPath) const;

    void load();
    void save();

signals:
    void tracksChanged();

private:
    explicit MusicManager(QObject *parent = nullptr);

    struct TrackEntry {
        QString path;
        QString lyrics;
    };
    QList<TrackEntry> m_tracks;
};