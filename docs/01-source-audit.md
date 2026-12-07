# Audit tecnico — ClubDJ Pro 1.6.7

## Pacchetto analizzato
- Bundle: `ClubDJPro.app`
- Nome visualizzato: ClubDJ Pro
- Bundle ID: `com.cubesoftware.clubdjpro`
- Versione: `1.6.7`
- Eseguibile: `ClubDJPro`
- Formato binario: Mach-O 64-bit ARM64
- Sistema minimo dichiarato nel bundle: macOS 26.6
- Framework UI rilevato: Qt / Qt Quick (QML)
- Il pacchetto contiene framework Qt, librerie multimediali, FFmpeg, BASS e ProjectM.

## Simboli e stringhe funzionali individuati
L'analisi statica delle stringhe dell'eseguibile mostra riferimenti a:
- `DeckA`, `DeckB`, caricamento/scaricamento deck e controlli di trasporto
- BPM rilevato e override BPM
- Key detection, key shift, Camelot e auto key match
- Cue point, hot cue, loop in/out e loop state
- Audio engine, master mixer, monitor mixer, split e crossfader
- Stem analysis e stem mixer
- VideoEngine, caricamento video, output video per deck A e deck B
- RecordingEngine, render worker, stato e salvataggio registrazioni
- ProjectM engine/worker, preset e visualizer PCM sink
- MIDI input/output, keyboard input e device discovery
- Sampler e gestione volume/layout

## Risorse
- Cartella `audio`: 57 file audio (campioni, demo e risorse sonore)
- `projectm_presets`: 4.709 preset `.milk`
- `projectm_textures`: 66 texture
- FFmpeg incluso nel bundle
- librerie BASS e relative componenti rilevate nel bundle

## Limiti dell'analisi
- Il file fornito è un'applicazione compilata, non un repository sorgente.
- I nomi di classi, metodi e stringhe non dimostrano da soli il comportamento completo delle funzioni.
- L'interfaccia e i flussi completi non sono stati recuperati come sorgenti QML leggibili.
- La build fornita è ARM64: non è stata trovata una build Intel nello stesso pacchetto.
- La firma e le risorse originali non vengono riutilizzate nel nuovo prodotto.

## Conseguenza progettuale
La nuova applicazione sarà reimplementata da zero, usando l'audit come inventario funzionale. I moduli proprietari saranno sostituiti da componenti scelti e integrati in modo indipendente, verificando licenze, compatibilità e prestazioni.
