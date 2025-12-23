#include "ThemeController.h"
#include "ThemeManager.h"
#include "NowPlayingWidget.h"
#include <QWidget>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>

ThemeController::ThemeController(QWidget *central, QListWidget *nav, NowPlayingWidget *player,
                                 QLineEdit *lyricsInput, QPushButton *downloadBtn, QObject *parent)
    : QObject(parent),
      m_central(central), m_nav(nav), m_player(player),
      m_lyricsInput(lyricsInput), m_downloadBtn(downloadBtn)
{
    connect(&ThemeManager::instance(), &ThemeManager::themeChanged, this, &ThemeController::applyTheme);
    applyTheme();
}

void ThemeController::applyTheme()
{
    QColor winBg = ThemeManager::instance().windowBackgroundColor();
    QColor compBg = ThemeManager::instance().componentBackgroundColor();
    QColor fg = ThemeManager::instance().fontColor();
    double opa = ThemeManager::instance().componentOpacity();
    int fsz = ThemeManager::instance().fontSize();

    QString winRgba = QString("rgba(%1,%2,%3,255)").arg(winBg.red()).arg(winBg.green()).arg(winBg.blue());
    QString compRgba = QString("rgba(%1,%2,%3,%4)").arg(compBg.red()).arg(compBg.green()).arg(compBg.blue()).arg(int(opa*255));

    if (m_central) m_central->setStyleSheet(QString("background:%1;").arg(winRgba));
    if (m_nav) m_nav->setStyleSheet(QString("QListWidget { background:%1; color:%2; padding:12px; }"
                                           "QListWidget::item { height:46px; padding-left:10px; }"
                                           "QListWidget::item:selected { background: rgba(0,0,0,0.04); border-radius:6px; }")
                                   .arg(compRgba).arg(fg.name()));
    if (m_player) m_player->setStyleSheet(QString("background:%1; border-top:1px solid rgba(0,0,0,0.04);").arg(compRgba));
    if (m_lyricsInput) {
        QString lineStyle = QString("QLineEdit { background:%1; color:%2; font-size:%3pt; padding:6px; border:1px solid #cccccc; border-radius:4px; }")
                                .arg(compRgba).arg(fg.name()).arg(fsz);
        m_lyricsInput->setStyleSheet(lineStyle);
    }
    if (m_downloadBtn) {
        QString btnStyle = QString("QPushButton { background:%1; color:%2; font-size:%3pt; padding:6px 10px; border-radius:4px; }")
                                .arg(compRgba).arg(fg.name()).arg(fsz);
        m_downloadBtn->setStyleSheet(btnStyle);
    }
}