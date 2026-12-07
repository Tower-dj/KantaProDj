#include "DeckSourceController.h"

DeckSourceController::DeckSourceController(QObject *parent) : QObject(parent) {}
QString DeckSourceController::deckATitle() const { return m_aTitle; }
QString DeckSourceController::deckBTitle() const { return m_bTitle; }
QString DeckSourceController::deckAVideoId() const { return m_aId; }
QString DeckSourceController::deckBVideoId() const { return m_bId; }

void DeckSourceController::loadYouTube(int deck, const QString &videoId, const QString &title)
{
    if (videoId.trimmed().isEmpty()) return;
    if (deck == 0) {
        m_aId = videoId;
        m_aTitle = title;
        emit deckAChanged();
    } else if (deck == 1) {
        m_bId = videoId;
        m_bTitle = title;
        emit deckBChanged();
    } else return;
    emit youtubeLoadRequested(deck, videoId);
}
