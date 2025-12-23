#include "MusicManager.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

MusicManager::MusicManager(QObject *parent)
    : QObject(parent)
{
    load();
}

MusicManager &MusicManager::instance()
{
    static MusicManager inst;
    return inst;
}

QStringList MusicManager::tracks() const
{
    QStringList list;
    for (const auto &t : m_tracks) list.append(t.path);
    return list;
}

void MusicManager::addTracks(const QStringList &paths)
{
    bool changed = false;
    for (const QString &p : paths) {
        bool exists = false;
        for (const auto &e : m_tracks) {
            if (e.path == p) { exists = true; break; }
        }
        if (!exists) {
            TrackEntry te; te.path = p; te.lyrics.clear();
            m_tracks.append(te);
            changed = true;
        }
    }
    if (changed) {
        save();
        emit tracksChanged();
    }
}

void MusicManager::setLyricsForTrack(const QString &trackPath, const QString &lrcPath)
{
    for (auto &e : m_tracks) {
        if (e.path == trackPath) {
            if (e.lyrics != lrcPath) {
                e.lyrics = lrcPath;
                save();
                emit tracksChanged();
            }
            return;
        }
    }
}

QString MusicManager::lyricsForTrack(const QString &trackPath) const
{
    for (const auto &e : m_tracks) {
        if (e.path == trackPath) return e.lyrics;
    }
    return QString();
}

void MusicManager::load()
{
    m_tracks.clear();
    QString appDir = QCoreApplication::applicationDirPath();
    QDir().mkpath(appDir);
    QString filePath = appDir + QDir::separator() + "tracks.json";
    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly)) return;
    QByteArray data = f.readAll();
    f.close();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) return;
    QJsonArray arr = doc.array();
    for (const auto &v : arr) {
        if (!v.isObject()) continue;
        QJsonObject o = v.toObject();
        TrackEntry te;
        te.path = o.value("path").toString();
        te.lyrics = o.value("lyrics").toString();
        if (!te.path.isEmpty()) m_tracks.append(te);
    }
}

void MusicManager::save()
{
    QString appDir = QCoreApplication::applicationDirPath();
    QDir().mkpath(appDir);
    QString filePath = appDir + QDir::separator() + "tracks.json";
    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly)) return;
    QJsonArray arr;
    for (const auto &e : m_tracks) {
        QJsonObject o;
        o["path"] = e.path;
        o["lyrics"] = e.lyrics;
        arr.append(o);
    }
    QJsonDocument doc(arr);
    f.write(doc.toJson());
    f.close();
}
