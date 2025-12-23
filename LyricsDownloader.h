#pragma once
#include <QObject>

class QLineEdit;
class QPushButton;

class LyricsDownloader : public QObject
{
    Q_OBJECT
public:
    explicit LyricsDownloader(QLineEdit *input, QPushButton *btn, QObject *parent = nullptr);

private slots:
    void onDownloadClicked();

private:
    QLineEdit *m_input;
    QPushButton *m_btn;
    class QNetworkAccessManager *m_net = nullptr;
};