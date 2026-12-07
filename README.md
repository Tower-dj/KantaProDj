# KantaProDJ 0.2.0

Nuovo progetto indipendente per macOS, con layout workstation ispirato all'organizzazione operativa di ClubDJ Pro: browser a sinistra, doppio deck e mixer al centro, dock performance a destra, waveform e sampler sempre visibili.

## Funzioni presenti nello scaffold
- Schermata unica con browser locale / YouTube.
- Ricerca YouTube Data API v3 (richiede API key personale).
- Risultati con miniature, titolo e canale.
- Pulsanti LOAD A / LOAD B.
- Due player YouTube ufficiali indipendenti incorporati nei deck.
- Dock sempre visibili: Hot Cue, Loop, FX, Record/Visual, LED Wall.
- Struttura backend separata per audio, video, ricerca e assegnazione deck.

## Limiti importanti
Questa versione è uno scaffold di interfaccia e integrazione, non un software DJ pronto per performance.
Il player YouTube ufficiale mantiene i controlli e le regole della piattaforma. Non vengono estratti o scaricati stream. Le funzioni di mixing audio professionale, pitch/time-stretch, cue precisi e waveform da contenuto YouTube non sono implementate attraverso il player incorporato. Per quelle funzioni serviranno file locali o sorgenti con licenza e accesso tecnico appropriato.
La ricerca usa YouTube Data API v3 e quindi richiede una API key configurata dall'utente. Le quote API dipendono dal progetto Google Cloud.

## Build
Qt 6.6+ con Core, Gui, Qml, Quick, QuickControls2, Multimedia, Network e WebEngineQuick.
```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$HOME/Qt/6.x.x/macos"
cmake --build build --config Release
```

## Stato
- UI one-screen: prototipo implementato.
- YouTube API search: implementazione client pronta per test con API key.
- LOAD A / LOAD B: assegnazione ID/titolo e apertura player ufficiale nel deck.
- Audio engine real-time: da implementare.
- Video mixing/LED output: UI e manager iniziale, rendering program da implementare.
