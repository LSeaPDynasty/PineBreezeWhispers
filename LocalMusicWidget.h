#pragma once

#include <QWidget>

class QListWidget;
class QPushButton;
class QListWidgetItem;

class LocalMusicWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LocalMusicWidget(QWidget *parent = nullptr);

private slots:
    void onImportClicked();
    void refreshList();
    void onItemDoubleClicked(QListWidgetItem *item);
    void onItemContextMenu(const QPoint &pos);
    void onAssignLyricsForItem();

private:
    QListWidget *m_list;
    QPushButton *m_importBtn;
    QListWidgetItem *m_contextItem = nullptr;
};
