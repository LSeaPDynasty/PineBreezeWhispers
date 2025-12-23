#include "NavigationController.h"
#include <QListWidget>
#include <QStackedWidget>

NavigationController::NavigationController(QListWidget *nav, QStackedWidget *stack, QObject *parent)
    : QObject(parent), m_nav(nav), m_stack(stack)
{
    if (!m_nav || !m_stack) return;
    connect(m_nav, &QListWidget::currentRowChanged, this, [this](int row){
        if (row >=0 && row < m_stack->count()) {
            m_stack->setCurrentIndex(row);
        }
    });
}