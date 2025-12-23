#pragma once
#include <QObject>

class QListWidget;
class QStackedWidget;

class NavigationController : public QObject
{
    Q_OBJECT
public:
    explicit NavigationController(QListWidget *nav, QStackedWidget *stack, QObject *parent = nullptr);

private:
    QListWidget *m_nav;
    QStackedWidget *m_stack;
};