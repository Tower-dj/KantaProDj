# KantaProDJ 0.3.0

Workstation DJ per macOS con doppio deck, mixer centrale, browser locale/YouTube e uscita video in sviluppo.

## Funzioni operative implementate
- Due deck audio locali indipendenti basati su Qt Multimedia.
- Caricamento file audio separato su Deck A e Deck B.
- Play, pausa, stop e seek indipendenti per i due deck.
- Crossfader software collegato ai livelli di uscita dei due deck.
- Ricerca YouTube Data API v3 (richiede API key personale) e player video ufficiali separati.
- Interfaccia one-screen con doppio deck e mixer.

## Limiti tecnici
La riproduzione locale usa il backend standard Qt Multimedia e l'uscita audio di sistema. È un primo percorso audio operativo, non ancora un motore DJ professionale a bassa latenza. Non sono ancora implementati pitch/time-stretch, beatmatching, cue in cuffia, equalizzatore DSP, effetti audio real-time, registrazione del master o waveform analitiche.
I player YouTube sono video incorporati e restano separati dal motore audio locale: non vengono estratti o scaricati stream.
La selezione di un display aggiuntivo e il rendering LED wall sono ancora da completare.

## Build
Qt 6.6+ con Core, Gui, Qml, Quick, QuickControls2, Multimedia, Network e WebEngineQuick.
```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$HOME/Qt/6.x.x/macos"
cmake --build build --config Release
```

## Prossime fasi
1. Test su macOS dei formati audio e gestione errori/device.
2. Cue point e hot cue su file locali.
3. Mixer DSP: gain, EQ, filtro e curva crossfader configurabile.
4. Uscita video secondaria indipendente e visualizzatore.
