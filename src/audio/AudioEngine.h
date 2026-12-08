#pragma once
#include <QObject>
#include <QString>
#include <QMediaPlayer>
class QAudioOutput;
class AudioEngine final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool ready READ ready NOTIFY readyChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    Q_PROPERTY(QString deckATitle READ deckATitle NOTIFY deckAChanged)
    Q_PROPERTY(QString deckBTitle READ deckBTitle NOTIFY deckBChanged)
    Q_PROPERTY(bool deckAPlaying READ deckAPlaying NOTIFY deckAChanged)
    Q_PROPERTY(bool deckBPlaying READ deckBPlaying NOTIFY deckBChanged)
    Q_PROPERTY(qint64 deckAPosition READ deckAPosition NOTIFY deckAChanged)
    Q_PROPERTY(qint64 deckBPosition READ deckBPosition NOTIFY deckBChanged)
    Q_PROPERTY(qint64 deckADuration READ deckADuration NOTIFY deckAChanged)
    Q_PROPERTY(qint64 deckBDuration READ deckBDuration NOTIFY deckBChanged)
public:
    explicit AudioEngine(QObject *parent = nullptr);
    bool ready() const; QString status() const;
    QString deckATitle() const; QString deckBTitle() const;
    bool deckAPlaying() const; bool deckBPlaying() const;
    qint64 deckAPosition() const; qint64 deckBPosition() const;
    qint64 deckADuration() const; qint64 deckBDuration() const;
    Q_INVOKABLE void initialize();
    Q_INVOKABLE void loadTrack(int deck, const QString &path);
    Q_INVOKABLE void playPause(int deck);
    Q_INVOKABLE void stop(int deck);
    Q_INVOKABLE void setPosition(int deck, qint64 position);
    Q_INVOKABLE void setCrossfader(qreal value);
    Q_INVOKABLE void setDeckVolume(int deck, qreal value);
signals:
    void readyChanged(); void statusChanged();
    void deckAChanged(); void deckBChanged();
    void trackLoadRequested(int deck, const QString &path);
private:
    QMediaPlayer *player(int deck) const;
    void updateDeck(int deck);
    void updateStatus(const QString &message);
    QMediaPlayer *m_players[2] = {nullptr, nullptr};
    QAudioOutput *m_outputs[2] = {nullptr, nullptr};
    qreal m_crossfader = 0.5;
    qreal m_deckVolumes[2] = {1.0, 1.0};
    bool m_ready = false;
    QString m_status = QStringLiteral("Motore audio non inizializzato");
};
