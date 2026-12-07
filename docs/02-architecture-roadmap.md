# Architettura e roadmap

## Architettura logica
1. UI Qt Quick: dashboard, deck, mixer, libreria, video studio, preferenze.
2. Session Core: stato sessione, routing, scene, mapping comandi.
3. Audio Core: callback real-time, clock, deck players, mixer, EQ, cue, loop, FX.
4. Analysis Services: BPM, beatgrid, key, waveform, loudness e metadata.
5. Video Core: decoder, due sorgenti indipendenti, transizioni, compositing.
6. Output Manager: display enumeration, preview/program, fullscreen output e profili LED.
7. Visual Engine: shader, visualizer reattivi all'audio, overlay e template.
8. Recording: registrazione master audio e program video con timestamp sincronizzati.
9. Controller Layer: MIDI learn, mapping, HID/keyboard.
10. Library: database locale, crate, playlist, tag e ricerca.

## Regole di progettazione
- Il thread audio non deve eseguire I/O, allocazioni o operazioni UI.
- Il clock audio è riferimento temporale; video e recording devono sincronizzarsi con timestamp.
- Audio crossfader e video crossfader sono indipendenti, con opzione link.
- Preview e Program sono superfici distinte.
- Le uscite esterne non devono spostare o interrompere la UI principale.
- Il database deve essere migrabile e salvato fuori dal bundle applicativo.

## Roadmap proposta
### Fase 0 — Fondazioni
- [x] Inventario statico del bundle
- [x] Identificazione stack Qt/QML e architettura ARM64
- [x] Nuovo scaffold CMake/C++/QML
- [ ] Verifica toolchain Qt locale e build macOS

### Fase 1 — DJ Core
- [ ] Device manager audio
- [ ] Due deck indipendenti
- [ ] Mixer master/monitor, EQ e crossfader
- [ ] Cue, hot cue, loop, pitch e sync
- [ ] Waveform e beatgrid

### Fase 2 — Library & Analysis
- [ ] Database SQLite
- [ ] Import cartelle e scansione metadata
- [ ] Analisi BPM/key e waveform cache
- [ ] Playlist, crate, smart filters

### Fase 3 — Video & LED Wall
- [ ] Due player video indipendenti
- [ ] Video crossfader separato
- [ ] Preview/Program
- [ ] Schermo secondario fullscreen
- [ ] Canvas LED wall con aspect ratio e risoluzioni personalizzate
- [ ] Logo, sponsor, lower-third, titoli e scene

### Fase 4 — Performance
- [ ] FX audio/video sincronizzati
- [ ] MIDI learn e controller mapping
- [ ] Sampler e performance pads
- [ ] Recording audio/video
- [ ] Visualizer reattivi al beat

### Fase 5 — Distribuzione
- [ ] Test Apple Silicon
- [ ] Test Intel
- [ ] Universal build
- [ ] Firma e notarizzazione
- [ ] DMG installer e aggiornamento versione

## Moduli nuovi prioritari
- LED Wall Studio con zone e layout multipli
- Event Branding per venue/evento/sponsor
- Scene scheduler con cue visivi temporizzati
- Safe Mode per eventi live e ripristino sessione
- Backup automatico della sessione e recovery dopo crash
- Output preview/program indipendenti
