# Build macOS Apple Silicon e Intel

La workflow `.github/workflows/build-macos.yml` compila due pacchetti separati:

| Pacchetto | Runner | Architettura |
|---|---|---|
| Apple Silicon | macOS 26 arm64 | arm64 |
| Intel | macOS 26 Intel | x86_64 |

## Avvio
La build parte automaticamente a ogni push su `main`, sui tag `v*` oppure manualmente dalla scheda Actions di GitHub.

## Output
Ogni job produce:
- `KantaProDJ-macOS-arm64.zip` oppure `KantaProDJ-macOS-x86_64.zip`
- DMG corrispondente
- `SHA256SUMS.txt`

## Note
- Le build sono separate e native; non è una Universal Binary.
- Qt 6.12.0 è installato dalla workflow con Qt WebEngine e Multimedia.
- Il bundle viene elaborato con `macdeployqt` per includere framework, plugin e import QML.
- La workflow non firma con Developer ID né notarizza. I pacchetti sono build di test; macOS può richiedere l'apertura tramite controllo-click > Apri.
- La compilazione non certifica ancora la piena operatività delle funzioni audio/video: il motore audio real-time e il rendering LED wall restano da sviluppare.
