#include "ThemeWidget.h"
#include "ThemeManager.h"
#include <QPushButton>
#include <QSlider>
#include <QSpinBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QColorDialog>

static QString rgbaString(const QColor &c, double opa = 1.0) {
    return QString("rgba(%1,%2,%3,%4)").arg(c.red()).arg(c.green()).arg(c.blue()).arg(int(opa*255));
}
static QString contrastTextColor(const QColor &c) {
    int brightness = (c.red()*299 + c.green()*587 + c.blue()*114) / 1000;
    return (brightness > 125) ? "#000000" : "#ffffff";
}

ThemeWidget::ThemeWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *lay = new QVBoxLayout(this);
    lay->setContentsMargins(8,8,8,8);

    QLabel *header = new QLabel(tr("主题设置"));
    header->setStyleSheet("font-weight:600; font-size:16px;");
    lay->addWidget(header);

    QHBoxLayout *row1 = new QHBoxLayout;
    m_bgBtn = new QPushButton(tr("窗口背景"));
    m_compBgBtn = new QPushButton(tr("组件背景"));
    m_fontBtn = new QPushButton(tr("字体颜色"));
    row1->addWidget(m_bgBtn);
    row1->addWidget(m_compBgBtn);
    row1->addWidget(m_fontBtn);
    row1->addStretch();
    lay->addLayout(row1);

    QHBoxLayout *row2 = new QHBoxLayout;
    m_opacitySlider = new QSlider(Qt::Horizontal);
    m_opacitySlider->setRange(0,100);
    m_opacitySlider->setValue(static_cast<int>(ThemeManager::instance().componentOpacity()*100));
    row2->addWidget(new QLabel(tr("组件透明度")));
    row2->addWidget(m_opacitySlider);
    lay->addLayout(row2);

    QHBoxLayout *row3 = new QHBoxLayout;
    m_fontSpin = new QSpinBox;
    m_fontSpin->setRange(8,24);
    m_fontSpin->setValue(ThemeManager::instance().fontSize());
    row3->addWidget(new QLabel(tr("字体大小 (pt)")));
    row3->addWidget(m_fontSpin);
    row3->addStretch();
    lay->addLayout(row3);

    m_preview = new QLabel(tr("预览文本：窗口背景 · 组件背景 · 按钮 · 输入框"));
    m_preview->setFixedHeight(80);
    m_preview->setAlignment(Qt::AlignCenter);
    lay->addWidget(m_preview);

    connect(m_bgBtn, &QPushButton::clicked, this, &ThemeWidget::onPickBg);
    connect(m_compBgBtn, &QPushButton::clicked, this, &ThemeWidget::onPickComponentBg);
    connect(m_fontBtn, &QPushButton::clicked, this, &ThemeWidget::onPickFont);
    connect(m_opacitySlider, &QSlider::valueChanged, this, &ThemeWidget::onOpacityChanged);
    connect(m_fontSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &ThemeWidget::onFontSizeChanged);
    connect(&ThemeManager::instance(), &ThemeManager::themeChanged, this, &ThemeWidget::applyPreview);
    connect(&ThemeManager::instance(), &ThemeManager::themeChanged, this, &ThemeWidget::applyTheme);

    applyPreview();
    applyTheme();
}

void ThemeWidget::onPickBg()
{
    QColor c = QColorDialog::getColor(ThemeManager::instance().windowBackgroundColor(), this, tr("选择窗口背景颜色"));
    if (c.isValid()) {
        ThemeManager::instance().setWindowBackgroundColor(c);
    }
}

void ThemeWidget::onPickComponentBg()
{
    QColor c = QColorDialog::getColor(ThemeManager::instance().componentBackgroundColor(), this, tr("选择组件背景颜色"));
    if (c.isValid()) {
        ThemeManager::instance().setComponentBackgroundColor(c);
    }
}

void ThemeWidget::onPickFont()
{
    QColor c = QColorDialog::getColor(ThemeManager::instance().fontColor(), this, tr("选择字体颜色"));
    if (c.isValid()) {
        ThemeManager::instance().setFontColor(c);
    }
}

void ThemeWidget::onOpacityChanged(int v)
{
    ThemeManager::instance().setComponentOpacity(v / 100.0);
}

void ThemeWidget::onFontSizeChanged(int v)
{
    ThemeManager::instance().setFontSize(v);
}

void ThemeWidget::applyPreview()
{
    QColor winBg = ThemeManager::instance().windowBackgroundColor();
    QColor compBg = ThemeManager::instance().componentBackgroundColor();
    QColor fg = ThemeManager::instance().fontColor();
    double opa = ThemeManager::instance().componentOpacity();
    int fsz = ThemeManager::instance().fontSize();

    QString winRgba = rgbaString(winBg, 1.0);
    QString compRgba = rgbaString(compBg, opa);

    m_preview->setStyleSheet(QString("QLabel { background:%1; color:%2; font-size:%3pt; border-radius:8px; padding:8px; }")
                              .arg(winRgba).arg(fg.name()).arg(fsz));
    m_preview->setText(tr("窗口示例\n[组件示例背景]"));
    applyTheme();
}

void ThemeWidget::applyTheme()
{
    QColor winBg = ThemeManager::instance().windowBackgroundColor();
    QColor compBg = ThemeManager::instance().componentBackgroundColor();
    QColor fg = ThemeManager::instance().fontColor();
    double opa = ThemeManager::instance().componentOpacity();
    int fsz = ThemeManager::instance().fontSize();

    QString compRgba = rgbaString(compBg, opa);
    QString winRgba = rgbaString(winBg, 1.0);

    QString compText = contrastTextColor(compBg);
    QString winText = contrastTextColor(winBg);
    QString fontTextContrast = contrastTextColor(fg);

    // 窗口背景按钮显示窗口色，组件背景按钮显示组件色，字体按钮显示字体色
    m_bgBtn->setStyleSheet(QString("QPushButton { background:%1; color:%2; font-size:%3pt; padding:6px 10px; border-radius:6px; }")
                           .arg(winRgba).arg(winText).arg(fsz));
    m_compBgBtn->setStyleSheet(QString("QPushButton { background:%1; color:%2; font-size:%3pt; padding:6px 10px; border-radius:6px; }")
                               .arg(compRgba).arg(compText).arg(fsz));
    m_fontBtn->setStyleSheet(QString("QPushButton { background:%1; color:%2; font-size:%3pt; padding:6px 10px; border-radius:6px; }")
                             .arg(rgbaString(fg, opa)).arg(fontTextContrast).arg(fsz));

    // 滑块与 SpinBox 字体大小
    m_opacitySlider->setStyleSheet(QString("QSlider { height:10px; }"));
    m_fontSpin->setStyleSheet(QString("QSpinBox { font-size:%1pt; }").arg(fsz));
}
