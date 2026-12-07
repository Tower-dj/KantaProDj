#pragma once
#include <QObject>
#include <QString>

class DeckSourceController final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString deckATitle READ deckATitle NOTIFY deckAChanged)
    Q_PROPERTY(QString deckBTitle READ deckBTitle NOTIFY deckBChanged)
    Q_PROPERTY(QString deckAVideoId READ deckAVideoId NOTIFY deckAChanged)
    Q_PROPERTY(QString deckBVideoId READ deckBVideoId NOTIFY deckBChanged)
public:
    explicit DeckSourceController(QObject *parent = nullptr);
    QString deckATitle() const;
    QString deckBTitle() const;
    QString deckAVideoId() const;
    QString deckBVideoId() const;

    Q_INVOKABLE void loadYouTube(int deck, const QString &videoId, const QString &title);

signals:
    void deckAChanged();
    void deckBChanged();
    void youtubeLoadRequested(int deck, const QString &videoId);

private:
    QString m_aTitle = QStringLiteral("DECK A — EMPTY");
    QString m_bTitle = QStringLiteral("DECK B — EMPTY");
    QString m_aId;
    QString m_bId;
};
