#include "AudioEngine.h"
#include <QAudioOutput>
#include <QFileInfo>
#include <QUrl>
AudioEngine::AudioEngine(QObject *parent) : QObject(parent) {
    for (int i=0;i<2;++i) {
        m_players[i]=new QMediaPlayer(this);
        m_outputs[i]=new QAudioOutput(this);
        m_players[i]->setAudioOutput(m_outputs[i]);
        connect(m_players[i], &QMediaPlayer::playbackStateChanged, this, [this,i](QMediaPlayer::PlaybackState){updateDeck(i);});
        connect(m_players[i], &QMediaPlayer::positionChanged, this, [this,i](qint64){updateDeck(i);});
        connect(m_players[i], &QMediaPlayer::durationChanged, this, [this,i](qint64){updateDeck(i);});
        connect(m_players[i], &QMediaPlayer::errorOccurred, this, [this,i](QMediaPlayer::Error,const QString &e){updateStatus(QStringLiteral("Deck %1: %2").arg(i==0 ? "A":"B",e));});
    }
    setCrossfader(0.5);
}
bool AudioEngine::ready() const{return m_ready;}
QString AudioEngine::status() const{return m_status;}
QString AudioEngine::deckATitle() const{return m_players[0]->source().isLocalFile()?QFileInfo(m_players[0]->source().toLocalFile()).fileName():QStringLiteral("DECK A — EMPTY");}
QString AudioEngine::deckBTitle() const{return m_players[1]->source().isLocalFile()?QFileInfo(m_players[1]->source().toLocalFile()).fileName():QStringLiteral("DECK B — EMPTY");}
bool AudioEngine::deckAPlaying() const{return m_players[0]->playbackState()==QMediaPlayer::PlayingState;}
bool AudioEngine::deckBPlaying() const{return m_players[1]->playbackState()==QMediaPlayer::PlayingState;}
qint64 AudioEngine::deckAPosition() const{return m_players[0]->position();}
qint64 AudioEngine::deckBPosition() const{return m_players[1]->position();}
qint64 AudioEngine::deckADuration() const{return m_players[0]->duration();}
qint64 AudioEngine::deckBDuration() const{return m_players[1]->duration();}
QMediaPlayer *AudioEngine::player(int d) const{return d>=0&&d<2?m_players[d]:nullptr;}
void AudioEngine::initialize(){if(m_ready)return;m_ready=true;updateStatus(QStringLiteral("Audio locale pronto — 2 deck"));emit readyChanged();}
void AudioEngine::loadTrack(int d,const QString &path){
    auto *p=player(d);if(!p||path.trimmed().isEmpty())return;
    QFileInfo f(path);if(!f.exists()||!f.isFile()){updateStatus(QStringLiteral("File non trovato: %1").arg(path));return;}
    p->stop();p->setSource(QUrl::fromLocalFile(f.absoluteFilePath()));updateDeck(d);
    updateStatus(QStringLiteral("Caricamento Deck %1: %2").arg(d==0?"A":"B",f.fileName()));
    emit trackLoadRequested(d,f.absoluteFilePath());
}
void AudioEngine::playPause(int d){auto *p=player(d);if(!p||p->source().isEmpty()){updateStatus(QStringLiteral("Carica prima un file audio nel deck"));return;}if(p->playbackState()==QMediaPlayer::PlayingState)p->pause();else p->play();}
void AudioEngine::stop(int d){if(auto *p=player(d))p->stop();}
void AudioEngine::setPosition(int d,qint64 pos){if(auto *p=player(d))p->setPosition(qBound<qint64>(0,pos,p->duration()));}
void AudioEngine::setCrossfader(qreal v){m_crossfader=qBound<qreal>(0.0,v,1.0);m_outputs[0]->setVolume(m_deckVolumes[0]*(1.0-m_crossfader));m_outputs[1]->setVolume(m_deckVolumes[1]*m_crossfader);}
void AudioEngine::setDeckVolume(int d,qreal v){if(d<0||d>1)return;m_deckVolumes[d]=qBound<qreal>(0.0,v,1.0);setCrossfader(m_crossfader);}
void AudioEngine::updateDeck(int d){if(d==0)emit deckAChanged();else if(d==1)emit deckBChanged();}
void AudioEngine::updateStatus(const QString &s){if(m_status==s)return;m_status=s;emit statusChanged();}
