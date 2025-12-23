#include "LyricsDownloader.h"
#include <QLineEdit>
#include <QPushButton>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QToolTip>
#include <QCursor>
#include <QFile>
#include <QStandardPaths>
#include <QDir>
#include <QRegularExpression>
#include <QCoreApplication>

LyricsDownloader::LyricsDownloader(QLineEdit *input, QPushButton *btn, QObject *parent)
    : QObject(parent), m_input(input), m_btn(btn)
{
    m_net = new QNetworkAccessManager(this);
    if (m_btn && m_input) connect(m_btn, &QPushButton::clicked, this, &LyricsDownloader::onDownloadClicked);
}

void LyricsDownloader::onDownloadClicked()
{
    if (!m_input || !m_net) return;
    QString input = m_input->text().trimmed();
    if (input.isEmpty()) {
        QToolTip::showText(QCursor::pos(), tr("请输入歌曲标题或 URL"));
        return;
    }
    QString title = input;
    QString artist;
    if (input.contains('-')) {
        QStringList parts = input.split('-', Qt::SkipEmptyParts);
        if (parts.size() >= 2) {
            title = parts.last().trimmed();
            artist = parts.first().trimmed();
        }
    }
    QUrl url("https://api.lrc.cx/lyrics");
    QUrlQuery q;
    q.addQueryItem("title", title);
    if (!artist.isEmpty()) q.addQueryItem("artist", artist);
    url.setQuery(q);
    QNetworkRequest req(url);
    QNetworkReply *reply = m_net->get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply, title]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            QToolTip::showText(QCursor::pos(), tr("下载失败: %1").arg(reply->errorString()));
            return;
        }
        QByteArray data = reply->readAll();
        if (data.isEmpty()) {
            QToolTip::showText(QCursor::pos(), tr("未找到歌词"));
            return;
        }
        QString appDir = QCoreApplication::applicationDirPath();
        QDir().mkpath(appDir + QDir::separator() + "local_lyrics");
        QString safe = title;
        safe.replace(QRegularExpression(R"([\\/:*?"<>|])"), "_");
        QString filePath = appDir + QDir::separator() + "local_lyrics" + QDir::separator() + safe + ".lrc";
        QFile f(filePath);
        if (!f.open(QIODevice::WriteOnly)) {
            QToolTip::showText(QCursor::pos(), tr("保存失败: %1").arg(filePath));
            return;
        }
        f.write(data);
        f.close();
        QToolTip::showText(QCursor::pos(), tr("歌词已保存: %1").arg(filePath));
    });
}
