#pragma once

#include <QWidget>

class QPushButton;
class QSlider;
class QSpinBox;
class QLabel;

class ThemeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ThemeWidget(QWidget *parent = nullptr);

private slots:
    void onPickBg();
    void onPickComponentBg();
    void onPickFont();
    void onOpacityChanged(int v);
    void onFontSizeChanged(int v);
    void applyPreview();

private:
    void applyTheme();

    QPushButton *m_bgBtn;
    QPushButton *m_compBgBtn;
    QPushButton *m_fontBtn;
    QSlider *m_opacitySlider;
    QSpinBox *m_fontSpin;
    QLabel *m_preview;
};