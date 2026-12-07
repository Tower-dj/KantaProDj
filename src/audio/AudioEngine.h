#pragma once
#include <QObject>
#include <QString>

class AudioEngine final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool ready READ ready NOTIFY readyChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
public:
    explicit AudioEngine(QObject *parent = nullptr);
    bool ready() const;
    QString status() const;

    Q_INVOKABLE void initialize();
    Q_INVOKABLE void loadTrack(int deck, const QString &path);
    Q_INVOKABLE void playPause(int deck);
    Q_INVOKABLE void setCrossfader(qreal value);

signals:
    void readyChanged();
    void statusChanged();
    void trackLoadRequested(int deck, const QString &path);

private:
    bool m_ready = false;
    QString m_status = QStringLiteral("Audio engine non inizializzato");
};
