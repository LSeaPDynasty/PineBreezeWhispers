QT       += core gui
QT       += multimedia
QT       += network                # 新增：网络模块，用于下载歌词

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    LocalMusicWidget.cpp \
    MusicManager.cpp \
    PlayerManager.cpp \
    NowPlayingWidget.cpp \
    SongPageWidget.cpp \
    ThemeManager.cpp \
    ThemeWidget.cpp \
    NavigationController.cpp \
    LyricsDownloader.cpp \
    ThemeController.cpp

HEADERS += \
    mainwindow.h \
    LocalMusicWidget.h \
    MusicManager.h \
    PlayerManager.h \
    NowPlayingWidget.h \
    SongPageWidget.h \
    ThemeManager.h \
    ThemeWidget.h \
    NavigationController.h \
    LyricsDownloader.h \
    ThemeController.h

FORMS += \
    mainwindow.ui

TRANSLATIONS += \
    PineBreezeWhispers_zh_CN.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
