#include "LocalMusicWidget.h"
#include "MusicManager.h"
#include "ThemeManager.h"
#include "PlayerManager.h"
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFileDialog>
#include <QListWidgetItem>
#include <QFileInfo>
#include <QFile>
#include <QDir>
#include <QMenu>
#include <QCoreApplication>

LocalMusicWidget::LocalMusicWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *mainLay = new QVBoxLayout(this);
    mainLay->setContentsMargins(0,0,0,0);

    QLabel *header = new QLabel(tr("本地音乐"));
    header->setStyleSheet("font-size:18px; color:#ffffff;");
    mainLay->addWidget(header);

    QHBoxLayout *ctrlLay = new QHBoxLayout;
    m_importBtn = new QPushButton(tr("导入"));
    m_importBtn->setFixedWidth(120);
    ctrlLay->addWidget(m_importBtn);
    ctrlLay->addStretch();
    mainLay->addLayout(ctrlLay);

    m_list = new QListWidget;
    m_list->setStyleSheet("background:transparent; color:#e6e6e6;");
    m_list->setContextMenuPolicy(Qt::CustomContextMenu);
    mainLay->addWidget(m_list);
    mainLay->addStretch();

    connect(m_importBtn, &QPushButton::clicked, this, &LocalMusicWidget::onImportClicked);
    connect(&MusicManager::instance(), &MusicManager::tracksChanged, this, &LocalMusicWidget::refreshList);
    connect(m_list, &QListWidget::itemDoubleClicked, this, &LocalMusicWidget::onItemDoubleClicked);
    connect(m_list, &QListWidget::customContextMenuRequested, this, &LocalMusicWidget::onItemContextMenu);

    auto applyTheme = [this]() {
        QColor bg = ThemeManager::instance().componentBackgroundColor();
        QColor fg = ThemeManager::instance().fontColor();
        double opa = ThemeManager::instance().componentOpacity();
        int fsz = ThemeManager::instance().fontSize();
        QString compRgba = QString("rgba(%1,%2,%3,%4)").arg(bg.red()).arg(bg.green()).arg(bg.blue()).arg(int(opa*255));
        m_importBtn->setStyleSheet(QString("QPushButton { background:%1; color:%2; font-size:%3pt; padding:6px 12px; border-radius:6px; }")
                                   .arg(compRgba).arg(fg.name()).arg(fsz));
        m_list->setStyleSheet(QString("QListWidget { background:%1; color:%2; font-size:%3pt; }")
                              .arg(compRgba).arg(fg.name()).arg(fsz));
    };
    applyTheme();
    connect(&ThemeManager::instance(), &ThemeManager::themeChanged, this, applyTheme);

    refreshList();
}

void LocalMusicWidget::onImportClicked()
{
    QString caption = tr("选择音频文件");
    QString filter = tr("音频文件 (*.mp3 *.wav *.flac);;所有文件 (*)");
    QStringList files = QFileDialog::getOpenFileNames(this, caption, QString(), filter);
    if (files.isEmpty()) return;

    QString appDir = QCoreApplication::applicationDirPath();
    QDir musicDir(appDir + QDir::separator() + "music");
    musicDir.mkpath(".");

    QStringList copied;
    for (const QString &src : files) {
        QFileInfo fi(src);
        QString dest = musicDir.filePath(fi.fileName());
        if (QFile::exists(dest)) {
            QString base = fi.completeBaseName();
            QString ext = fi.suffix();
            int idx = 1;
            QString tryDest;
            do {
                tryDest = musicDir.filePath(QString("%1_%2.%3").arg(base).arg(idx).arg(ext));
                idx++;
            } while (QFile::exists(tryDest));
            dest = tryDest;
        }
        if (QFile::copy(src, dest)) {
            copied.append(QDir::toNativeSeparators(dest));
        }
    }
    if (!copied.isEmpty()) {
        MusicManager::instance().addTracks(copied);
    }
}

void LocalMusicWidget::onItemDoubleClicked(QListWidgetItem *item)
{
    if (!item) return;
    QString path = item->data(Qt::UserRole).toString();
    if (path.isEmpty()) return;
    PlayerManager::instance().setSource(path);
    PlayerManager::instance().play();
}

void LocalMusicWidget::onItemContextMenu(const QPoint &pos)
{
    QListWidgetItem *it = m_list->itemAt(pos);
    if (!it) return;
    m_contextItem = it;
    QMenu menu;
    QAction *playAct = menu.addAction(tr("播放"));
    QAction *assignAct = menu.addAction(tr("指定歌词"));
    QAction *removeAct = menu.addAction(tr("移除曲目"));
    QAction *act = menu.exec(m_list->viewport()->mapToGlobal(pos));
    if (act == playAct) {
        onItemDoubleClicked(it);
    } else if (act == assignAct) {
        onAssignLyricsForItem();
    } else if (act == removeAct) {
        QString path = it->data(Qt::UserRole).toString();
        MusicManager::instance().setLyricsForTrack(path, QString());
        MusicManager::instance().load();
        refreshList();
    }
    m_contextItem = nullptr;
}

void LocalMusicWidget::onAssignLyricsForItem()
{
    if (!m_contextItem) return;
    QString trackPath = m_contextItem->data(Qt::UserRole).toString();
    QString appDir = QCoreApplication::applicationDirPath();
    QDir lyricsDir(appDir + QDir::separator() + "local_lyrics");
    lyricsDir.mkpath(".");
    QString sel = QFileDialog::getOpenFileName(this, tr("选择 LRC 文件"), lyricsDir.path(), tr("歌词文件 (*.lrc);;所有文件 (*)"));
    if (sel.isEmpty()) return;
    QFileInfo fi(sel);
    QString dest = lyricsDir.filePath(fi.fileName());
    if (!QFile::exists(dest)) {
        QFile::copy(sel, dest);
    }
    MusicManager::instance().setLyricsForTrack(trackPath, QDir::toNativeSeparators(dest));
    refreshList();
}

void LocalMusicWidget::refreshList()
{
    m_list->clear();
    const QStringList tracks = MusicManager::instance().tracks();
    for (const QString &p : tracks) {
        QFileInfo fi(p);
        QString text = fi.fileName();
        QString lrc = MusicManager::instance().lyricsForTrack(p);
        if (!lrc.isEmpty()) text += "  [LRC]";
        QListWidgetItem *it = new QListWidgetItem(text);
        it->setToolTip(p + (lrc.isEmpty() ? QString() : ("\n歌词: " + lrc)));
        it->setData(Qt::UserRole, p);
        m_list->addItem(it);
    }
}
