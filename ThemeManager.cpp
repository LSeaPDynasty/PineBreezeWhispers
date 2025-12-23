#include "ThemeManager.h"
#include <QSettings>

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent)
{
    load();
}

ThemeManager &ThemeManager::instance()
{
    static ThemeManager inst;
    return inst;
}

// 新增：getters
QColor ThemeManager::windowBackgroundColor() const { return m_windowBg; }
QColor ThemeManager::componentBackgroundColor() const { return m_compBg; }

QColor ThemeManager::fontColor() const { return m_font; }
double ThemeManager::componentOpacity() const { return m_opacity; }
int ThemeManager::fontSize() const { return m_fontSize; }

// 新增：setters（按需持久化并 emit）
void ThemeManager::setWindowBackgroundColor(const QColor &c)
{
    if (c != m_windowBg) {
        m_windowBg = c;
        save();
        emit themeChanged();
    }
}

void ThemeManager::setComponentBackgroundColor(const QColor &c)
{
    if (c != m_compBg) {
        m_compBg = c;
        save();
        emit themeChanged();
    }
}

void ThemeManager::setFontColor(const QColor &c)
{
    if (c != m_font) {
        m_font = c;
        save();
        emit themeChanged();
    }
}

void ThemeManager::setComponentOpacity(double o)
{
    if (qFuzzyCompare(o + 1.0, m_opacity + 1.0) == false) {
        m_opacity = qBound(0.0, o, 1.0);
        save();
        emit themeChanged();
    }
}

void ThemeManager::setFontSize(int pt)
{
    if (pt != m_fontSize) {
        m_fontSize = pt;
        save();
        emit themeChanged();
    }
}

void ThemeManager::load()
{
    QSettings s;
    m_windowBg = s.value("theme/windowBackground", m_windowBg).value<QColor>();
    m_compBg = s.value("theme/componentBackground", m_compBg).value<QColor>();
    m_font = s.value("theme/font", m_font).value<QColor>();
    m_opacity = s.value("theme/opacity", m_opacity).toDouble();
    m_fontSize = s.value("theme/fontSize", m_fontSize).toInt();
}

void ThemeManager::save()
{
    QSettings s;
    s.setValue("theme/windowBackground", m_windowBg);
    s.setValue("theme/componentBackground", m_compBg);
    s.setValue("theme/font", m_font);
    s.setValue("theme/opacity", m_opacity);
    s.setValue("theme/fontSize", m_fontSize);
}
