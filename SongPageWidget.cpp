#include "SongPageWidget.h"
#include "MusicManager.h"
#include "PlayerManager.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QFileInfo>
#include <QFile>
#include <QRegularExpression>
#include <QListWidgetItem>
#include <QFont>
#include <QSize>

SongPageWidget::SongPageWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *lay = new QVBoxLayout(this);
    lay->setContentsMargins(12,12,12,12);

    m_titleLabel = new QLabel(tr("歌曲详情"));
    m_titleLabel->setStyleSheet("font-size:18px; font-weight:600;");
    lay->addWidget(m_titleLabel);

    m_lyricsList = new QListWidget;
    m_lyricsList->setStyleSheet("font-size:14px; background:transparent; border:0;");
    lay->addWidget(m_lyricsList);

    connect(&PlayerManager::instance(), &PlayerManager::positionChanged,
            this, &SongPageWidget::onPositionChanged, Qt::UniqueConnection);
}

void SongPageWidget::setTrackPath(const QString &trackPath)
{
    if (trackPath.isEmpty()) {
        m_titleLabel->setText(tr("歌曲详情"));
        m_lyricsList->clear();
        m_lyricsList->addItem(tr("未选择歌曲"));
        m_lines.clear();
        m_currentListIndex = -1;
        return;
    }
    QFileInfo fi(trackPath);
    m_titleLabel->setText(fi.fileName());

    QString lrcPath = MusicManager::instance().lyricsForTrack(trackPath);
    m_lyricsList->clear();
    m_lines.clear();
    m_currentListIndex = -1;
    m_lastPosition = 0;

    if (lrcPath.isEmpty() || !QFile::exists(lrcPath)) {
        m_lyricsList->addItem(tr("未找到关联歌词。可以在“下载歌词”页下载或右键为本地曲目指定歌词。"));
        return;
    }

    loadLrcFromFile(lrcPath);
}

void SongPageWidget::loadLrcFromFile(const QString &lrcPath)
{
    QFile f(lrcPath);
    if (!f.open(QIODevice::ReadOnly)) {
        m_lyricsList->addItem(tr("无法打开歌词文件：%1").arg(lrcPath));
        return;
    }
    QByteArray data = f.readAll();
    f.close();

    QString content = QString::fromUtf8(data);
    if (content.isEmpty()) {
        content = QString::fromLocal8Bit(data);
    }
    parseLrcContent(content);
}

void SongPageWidget::parseLrcContent(const QString &content)
{
    m_segments.clear();
    m_metadata.clear();

    QRegularExpression timeRe(R"(\[(\d{2}):(\d{2})(?:\.(\d{2,3}))?\])");
    QRegularExpression metaRe(R"(^\s*\[([A-Za-z]{1,})\s*:\s*(.+)\]\s*$)");
    QRegularExpression headerRe(R"(^\s*\[([A-Za-z0-9\u4e00-\u9fa5 _-]+)\]\s*$)");
    QStringList rawLines = content.split(QRegularExpression(R"(\r?\n)"), Qt::KeepEmptyParts);

    QVector<QPair<qint64, QString>> tempLines;
    QMap<QString,int> sectionCount;
    int currentSegmentIndex = -1;

    for (const QString &raw : rawLines) {
        QString line = raw.trimmed();
        if (line.isEmpty()) continue;

        QRegularExpressionMatch metaM = metaRe.match(line);
        if (metaM.hasMatch()) {
            QString tag = metaM.captured(1).toLower();
            QString val = metaM.captured(2).trimmed();
            m_metadata.insert(tag, val);
            continue;
        }

        QRegularExpressionMatch headerM = headerRe.match(line);
        if (headerM.hasMatch()) {
            QString base = headerM.captured(1).trimmed();
            int n = ++sectionCount[base];
            QString segName = (n > 1) ? QString("%1 %2").arg(base).arg(n) : base;
            Segment seg; seg.name = segName;
            m_segments.append(seg);
            currentSegmentIndex = m_segments.size() - 1;
            continue;
        }

        QRegularExpressionMatchIterator it = timeRe.globalMatch(line);
        QList<QRegularExpressionMatch> matches;
        while (it.hasNext()) matches.append(it.next());
        if (matches.isEmpty()) continue;

        QString lyricText = line;
        for (const auto &m : matches) {
            QString tsRaw = m.captured(0);
            lyricText.replace(tsRaw, "");
        }
        lyricText = lyricText.trimmed();
        if (lyricText.isEmpty()) continue;

        for (const auto &m : matches) {
            int mm = m.captured(1).toInt();
            int ss = m.captured(2).toInt();
            QString frac = m.captured(3);
            int ms = 0;
            if (!frac.isEmpty()) {
                if (frac.length() == 2) ms = frac.toInt() * 10;
                else if (frac.length() == 3) ms = frac.toInt();
                else ms = frac.toInt();
            }
            qint64 totalMs = mm * 60 * 1000 + ss * 1000 + ms;
            tempLines.append(qMakePair(totalMs, lyricText));
        }

        if (currentSegmentIndex < 0) {
            Segment seg; seg.name = QStringLiteral("Intro");
            m_segments.append(seg);
            currentSegmentIndex = m_segments.size() - 1;
        }
        m_segments[currentSegmentIndex].lines << lyricText;
    }

    std::sort(tempLines.begin(), tempLines.end(), [](const QPair<qint64, QString> &a, const QPair<qint64, QString> &b){
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second;
    });

    m_lyricsList->clear();
    const int pad = 6;
    QSize padSize(0,36);
    for (int i=0;i<pad;++i) {
        QListWidgetItem *padItem = new QListWidgetItem(QString());
        padItem->setFlags(Qt::NoItemFlags);
        padItem->setSizeHint(padSize);
        m_lyricsList->addItem(padItem);
    }

    m_lines.clear();
    qint64 lastTime = -1;
    QString lastText;
    for (int i=0;i<tempLines.size();++i) {
        qint64 t = tempLines[i].first;
        const QString &txt = tempLines[i].second;
        if (t == lastTime && txt == lastText) {
            m_lines.append(qMakePair(t, m_lyricsList->count()-1));
            continue;
        }
        QListWidgetItem *item = new QListWidgetItem(txt);
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        QFont fnt = item->font(); fnt.setPointSize(12); fnt.setWeight(QFont::Normal); item->setFont(fnt);
        item->setForeground(QColor("#888888"));
        item->setSizeHint(padSize);
        int listIndex = m_lyricsList->count();
        m_lyricsList->addItem(item);
        m_lines.append(qMakePair(t, listIndex));

        lastTime = t; lastText = txt;
    }

    for (int i=0;i<pad;++i) {
        QListWidgetItem *padItem = new QListWidgetItem(QString());
        padItem->setFlags(Qt::NoItemFlags);
        padItem->setSizeHint(padSize);
        m_lyricsList->addItem(padItem);
    }

    m_currentListIndex = -1;
    m_lastPosition = 0;

    QStringList pieces;
    for (const auto &seg : m_segments) {
        for (const QString &ln : seg.lines) {
            if (!ln.trimmed().isEmpty()) pieces << ln.trimmed();
        }
    }
    m_fullLyrics = pieces.join(QStringLiteral(" "));
}

void SongPageWidget::onPositionChanged(qint64 ms)
{
    if (ms < m_lastPosition && (m_lastPosition - ms) > 3000) {
        if (m_currentListIndex >= 0 && m_currentListIndex < m_lyricsList->count()) {
            QListWidgetItem *prev = m_lyricsList->item(m_currentListIndex);
            if (prev) {
                QFont fnt = prev->font(); fnt.setPointSize(12); fnt.setWeight(QFont::Normal); prev->setFont(fnt);
                prev->setForeground(QColor("#888888"));
                prev->setBackground(Qt::transparent);
            }
        }
        m_currentListIndex = -1;
    }
    m_lastPosition = ms;

    if (m_lines.isEmpty()) return;

    int idx = -1;
    int lo = 0, hi = m_lines.size() - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (m_lines[mid].first <= ms) {
            idx = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    int targetListIndex = -1;
    if (idx >= 0) targetListIndex = m_lines[idx].second;

    if (targetListIndex == m_currentListIndex) return;

    if (m_currentListIndex >= 0 && m_currentListIndex < m_lyricsList->count()) {
        QListWidgetItem *prev = m_lyricsList->item(m_currentListIndex);
        if (prev) {
            QFont fnt = prev->font(); fnt.setPointSize(12); fnt.setWeight(QFont::Normal); prev->setFont(fnt);
            prev->setForeground(QColor("#888888"));
            prev->setBackground(Qt::transparent);
        }
    }

    m_currentListIndex = targetListIndex;
    if (m_currentListIndex >= 0 && m_currentListIndex < m_lyricsList->count()) {
        QListWidgetItem *cur = m_lyricsList->item(m_currentListIndex);
        if (cur) {
            QFont fnt = cur->font(); fnt.setPointSize(16); fnt.setWeight(QFont::Bold); cur->setFont(fnt);
            cur->setForeground(QColor::fromRgb(255, 112, 67));
            cur->setBackground(Qt::transparent);
            m_lyricsList->setCurrentItem(cur);
            m_lyricsList->scrollToItem(cur, QAbstractItemView::PositionAtCenter);
        }
    }
}