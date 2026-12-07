#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QtWebEngineQuick/QtWebEngineQuick>
#include "core/SessionState.h"
#include "audio/AudioEngine.h"
#include "video/VideoOutputManager.h"
#include "youtube/YouTubeSearchModel.h"
#include "decks/DeckSourceController.h"

int main(int argc, char *argv[])
{
    QtWebEngineQuick::initialize();
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName("KantaProDJ");
    QGuiApplication::setOrganizationName("KantaPro");

    SessionState session;
    AudioEngine audio;
    VideoOutputManager video;
    YouTubeSearchModel youtube;
    DeckSourceController decks;

    QQmlApplicationEngine engine;
    auto *ctx = engine.rootContext();
    ctx->setContextProperty("sessionState", &session);
    ctx->setContextProperty("audioEngine", &audio);
    ctx->setContextProperty("videoOutputManager", &video);
    ctx->setContextProperty("youtubeSearch", &youtube);
    ctx->setContextProperty("deckSources", &decks);
    engine.loadFromModule("KantaProDJ", "Main");
    if (engine.rootObjects().isEmpty())
        return -1;
    return app.exec();
}
