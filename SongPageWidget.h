#pragma once

#include <QWidget>
#include <QString>
#include <QVector>
#include <QStringList>
#include <QMap>

QT_BEGIN_NAMESPACE
// ...existing code...
QT_END_NAMESPACE

class QLabel;
class QListWidget;

class SongPageWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SongPageWidget(QWidget *parent = nullptr);

    void setTrackPath(const QString &trackPath);

    QMap<QString, QString> metadata() const { return m_metadata; }

    struct Segment {
        QString name;
        QStringList lines;
    };

    const QVector<Segment>& segments() const { return m_segments; }

    QString fullLyrics() const { return m_fullLyrics; }

private slots:
    void onPositionChanged(qint64 ms);

private:
    void loadLrcFromFile(const QString &lrcPath);
    void parseLrcContent(const QString &content);

    QLabel *m_titleLabel;
    QListWidget *m_lyricsList;

    QVector<QPair<qint64, int>> m_lines;
    int m_currentListIndex = -1;

    qint64 m_lastPosition = 0;

    QString m_fullLyrics;

    QMap<QString, QString> m_metadata;

    QVector<Segment> m_segments;
};
