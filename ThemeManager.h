#pragma once

#include <QObject>
#include <QColor>

class ThemeManager : public QObject
{
    Q_OBJECT
public:
    static ThemeManager &instance();

    QColor windowBackgroundColor() const;
    QColor componentBackgroundColor() const;

    QColor fontColor() const;
    double componentOpacity() const;
    int fontSize() const;

    void setWindowBackgroundColor(const QColor &c);
    void setComponentBackgroundColor(const QColor &c);
    void setFontColor(const QColor &c);
    void setComponentOpacity(double o);
    void setFontSize(int pt);

signals:
    void themeChanged();

private:
    explicit ThemeManager(QObject *parent = nullptr);
    void load();
    void save();

    QColor m_windowBg = QColor("#ffffff");
    QColor m_compBg = QColor("#fafafa");
    QColor m_font = QColor("#222222");
    double m_opacity = 1.0;
    int m_fontSize = 10;
};