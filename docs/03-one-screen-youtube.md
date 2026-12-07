# One-screen layout e YouTube

## Disposizione
- Sinistra: browser con schede Local / YouTube, ricerca e risultati.
- Centro alto: Deck A, mixer centrale, Deck B.
- Centro: waveform A/B e beat overview.
- Centro basso: video preview/mix e sampler.
- Destra: dock fissato con Hot Cue, Loop, FX, Record/Visual e display routing.
- Fondo: stato master e stato dispositivi.

Le funzioni principali sono presentate contemporaneamente nella finestra principale, senza dipendere da finestre flottanti. Le dimensioni minime sono impostate per monitor desktop; su risoluzioni inferiori servirà un layout responsive alternativo.

## Ricerca YouTube
Il client usa `search.list` con `type=video`, `videoEmbeddable=true` e `maxResults=20`. I risultati vengono mostrati in una lista e possono essere assegnati a Deck A o Deck B.
La API key viene salvata nelle impostazioni utente Qt. In una distribuzione pubblica non andrà inserita una chiave condivisa nel sorgente: occorre gestire credenziali e quote in modo sicuro.

## Riproduzione nei deck
Ogni deck contiene un `WebEngineView` che carica il player ufficiale `youtube.com/embed/{videoId}`. Questo mantiene il player YouTube, l'attribuzione e le regole della piattaforma.
Non usare tecniche di estrazione degli URL media, download o rimozione degli annunci/controlli.
Il player incorporato non è un decoder DJ: le funzioni che richiedono accesso ai campioni PCM devono usare sorgenti audio locali o autorizzate.

## Riferimenti
- YouTube Data API search.list: https://developers.google.com/youtube/v3/docs/search/list
- YouTube Embedded Players: https://developers.google.com/youtube/player_parameters
- YouTube Developer Policies: https://developers.google.com/youtube/terms/developer-policies
