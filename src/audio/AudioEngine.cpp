#include "AudioEngine.h"
#include <QFileInfo>
#include <QDebug>

AudioEngine::AudioEngine(QObject *parent) : QObject(parent) {}
bool AudioEngine::ready() const { return m_ready; }
QString AudioEngine::status() const { return m_status; }

void AudioEngine::initialize()
{
    // TODO: implementare un backend audio low-latency con selezione device,
    // clock condiviso, mixer master/monitor e gestione errori.
    m_status = QStringLiteral("Backend audio da implementare");
    emit statusChanged();
}

void AudioEngine::loadTrack(int deck, const QString &path)
{
    if (deck < 0 || deck > 1 || !QFileInfo::exists(path))
        return;
    emit trackLoadRequested(deck, path);
}

void AudioEngine::playPause(int deck)
{
    Q_UNUSED(deck);
    // TODO: collegare il trasporto al motore audio real-time.
}

void AudioEngine::setCrossfader(qreal value)
{
    Q_UNUSED(value);
    // TODO: applicare curva crossfader e smoothing nel thread audio.
}
