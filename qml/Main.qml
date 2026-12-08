import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
import QtWebEngine
import QtQuick.Dialogs

ApplicationWindow {
    id: root
    Component.onCompleted: audioEngine.initialize()
    width: 1680; height: 980; minimumWidth: 1360; minimumHeight: 820
    visible: true; title: "KantaProDJ"; color: "#111317"
    property color panel: "#1c2026"
    property color edge: "#373d46"
    property color muted: "#9aa3ae"
    property color cyan: "#16a9df"
    property color lime: "#91e900"

    header: Rectangle {
        height: 42; color: "#191c21"; border.color: root.edge
        RowLayout {
            anchors.fill: parent; anchors.leftMargin: 12; anchors.rightMargin: 12
            Label { text: "KantaProDJ"; color: "white"; font.bold: true; font.italic: true; font.pixelSize: 17 }
            Label { text: "MASTER"; color: root.muted; font.pixelSize: 9 }
            Rectangle { width: 90; height: 9; color: "#303b2b"; radius: 2 }
            Item { Layout.fillWidth: true }
            Label { text: "CPU  ▰▰▰"; color: root.muted; font.pixelSize: 9 }
            Button { text: "DUAL DISPLAY"; onClicked: videoOutputManager.refreshDisplays() }
            Button { text: "SETTINGS" }
        }
    }

    ColumnLayout {
        anchors.fill: parent; anchors.margins: 7; spacing: 6
        Rectangle {
            Layout.fillWidth: true; height: 96; color: "#0b0e12"; border.color: root.edge; radius: 3
            Column {
                anchors.fill: parent; anchors.margins: 5; spacing: 3
                WaveDisplay { width: parent.width; height: 39; accent: root.cyan }
                WaveDisplay { width: parent.width; height: 39; accent: root.lime }
            }
        }
        RowLayout {
            Layout.fillWidth: true; spacing: 6
            TrackStrip { Layout.fillWidth: true; label: "A"; accent: root.cyan; title: audioEngine.deckATitle; keyText: "Cm" }
            TrackStrip { Layout.fillWidth: true; label: "B"; accent: root.lime; title: audioEngine.deckBTitle; keyText: "Ab" }
        }
        RowLayout {
            Layout.fillWidth: true; Layout.fillHeight: true; spacing: 8
            DeckSurface { Layout.fillWidth: true; Layout.fillHeight: true; deckIndex: 0; accent: root.cyan; title: audioEngine.deckATitle; videoId: deckSources.deckAVideoId }
            MixerSurface { Layout.preferredWidth: 180; Layout.fillHeight: true }
            DeckSurface { Layout.fillWidth: true; Layout.fillHeight: true; deckIndex: 1; accent: root.lime; title: audioEngine.deckBTitle; videoId: deckSources.deckBVideoId }
            ColumnLayout {
                Layout.preferredWidth: 190; Layout.fillHeight: true; spacing: 6
                DockPanel { Layout.fillWidth: true; Layout.fillHeight: true; heading: "HOT CUES"; contentText: "CUE 1     CUE 2\nCUE 3     CUE 4" }
                DockPanel { Layout.fillWidth: true; Layout.preferredHeight: 118; heading: "LOOP / BEAT"; contentText: "1/2     1     2     4\nIN       OUT     RELOOP" }
                DockPanel { Layout.fillWidth: true; Layout.preferredHeight: 142; heading: "FX RACK"; contentText: "ECHO     ━━━━━\nREVERB   ━━━━━\nFILTER   ━━━━━" }
                DockPanel { Layout.fillWidth: true; Layout.preferredHeight: 94; heading: "RECORD / VISUAL"; contentText: "REC     VISUALIZER\nDISPLAY / LED WALL" }
            }
        }
        Rectangle {
            Layout.fillWidth: true; height: 34; color: "#20242a"; border.color: root.edge
            RowLayout {
                anchors.fill: parent; anchors.leftMargin: 8; spacing: 18
                Repeater {
                    model: ["FILE MANAGER", "HOT CUES", "SAMPLER", "FX", "INFORMATION"]
                    delegate: Label { required property string modelData; text: modelData; color: index===0 ? root.cyan : root.muted; font.pixelSize: 10; font.bold: index===0 }
                }
            }
        }
        Rectangle {
            Layout.fillWidth: true; Layout.preferredHeight: 185; color: root.panel; border.color: root.edge; radius: 4
            RowLayout {
                anchors.fill: parent; anchors.margins: 8; spacing: 8
                Rectangle {
                    Layout.preferredWidth: 230; Layout.fillHeight: true; color: "#15191e"; radius: 3
                    Column {
                        anchors.fill: parent; anchors.margins: 9; spacing: 9
                        Repeater { model: ["Pictures", "Poker", "Released Projects", "test videos", "trump game", "Aug.202020 C Transfer"]
                            delegate: Label { required property string modelData; text: "▸  ▣  " + modelData; color: root.muted; font.pixelSize: 10 }
                        }
                    }
                }
                ColumnLayout {
                    Layout.fillWidth: true; Layout.fillHeight: true; spacing: 5
                    RowLayout {
                        Layout.fillWidth: true
                        TextField { id: youtubeQuery; Layout.fillWidth: true; placeholderText: "Search YouTube..."; font.pixelSize: 10; onAccepted: youtubeSearch.search(text) }
                        Button { text: youtubeSearch.searching ? "..." : "SEARCH"; enabled: !youtubeSearch.searching; onClicked: youtubeSearch.search(youtubeQuery.text) }
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        TextField { Layout.fillWidth: true; placeholderText: "YouTube Data API key"; text: youtubeSearch.apiKey; echoMode: TextInput.Password; font.pixelSize: 9; onEditingFinished: youtubeSearch.apiKey = text }
                        Label { text: youtubeSearch.error; visible: youtubeSearch.error.length > 0; color: "#ff7777"; font.pixelSize: 8; Layout.maximumWidth: 240; elide: Text.ElideRight }
                    }
                    ListView {
                        Layout.fillWidth: true; Layout.fillHeight: true; clip: true; spacing: 2; model: youtubeSearch
                        delegate: Rectangle {
                            required property string videoId
                            required property string title
                            required property string channel
                            width: ListView.view.width; height: 27; color: "#252a32"; radius: 2
                            RowLayout {
                                anchors.fill: parent; anchors.leftMargin: 5; anchors.rightMargin: 5; spacing: 5
                                Label { text: title + " — " + channel; color: "white"; font.pixelSize: 9; elide: Text.ElideRight; Layout.fillWidth: true }
                                Button { text: "A"; onClicked: deckSources.loadYouTube(0, videoId, title) }
                                Button { text: "B"; onClicked: deckSources.loadYouTube(1, videoId, title) }
                            }
                        }
                    }
                }
            }
        }
        Rectangle {
            Layout.fillWidth: true; height: 28; color: "#191c21"; border.color: root.edge
            RowLayout {
                anchors.fill: parent; anchors.leftMargin: 8; anchors.rightMargin: 8
                Label { text: "MASTER"; color: root.muted; font.pixelSize: 9 }
                Label { text: "A"; color: root.cyan; font.bold: true }
                Label { text: "B"; color: root.lime; font.bold: true }
                Item { Layout.fillWidth: true }
                Label { text: "AUDIO: " + audioEngine.status; color: root.muted; font.pixelSize: 9 }
                Label { text: "VIDEO OUT: " + videoOutputManager.displays.length + " DISPLAY(S)"; color: root.muted; font.pixelSize: 9 }
            }
        }
    }

    component TrackStrip: Rectangle {
        required property string label
        required property color accent
        required property string title
        required property string keyText
        height: 42; color: "#171b20"; border.color: accent; radius: 3
        RowLayout {
            anchors.fill: parent; anchors.margins: 7
            Label { text: label; color: accent; font.bold: true }
            Label { text: title; color: "white"; font.pixelSize: 10; elide: Text.ElideRight; Layout.fillWidth: true }
            Label { text: "KEY"; color: root.muted; font.pixelSize: 8 }
            Label { text: keyText; color: "white"; font.bold: true }
            Label { text: "REMAIN  3:03"; color: root.muted; font.pixelSize: 8 }
        }
    }

    component DeckSurface: Rectangle {
        required property int deckIndex
        required property color accent
        required property string title
        required property string videoId
        color: root.panel; border.color: root.edge; radius: 4
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 8; spacing: 6
            RowLayout {
                Label { text: deckIndex===0 ? "DECK A" : "DECK B"; color: accent; font.bold: true }
                Item { Layout.fillWidth: true }
                Label { text: "VINYL"; color: accent; font.pixelSize: 9; font.bold: true }
            }
            Rectangle {
                Layout.fillWidth: true; Layout.fillHeight: true; color: "#090b0f"; border.color: accent; radius: 4; clip: true
                WebEngineView {
                    anchors.fill: parent
                    visible: videoId.length > 0
                    url: videoId.length > 0 ? "https://www.youtube.com/embed/" + videoId + "?enablejsapi=1&playsinline=1" : "about:blank"
                    backgroundColor: "#090b0f"
                }
                Label { anchors.centerIn: parent; visible: videoId.length===0; text: title; color: root.muted; wrapMode: Text.WordWrap }
            }
            Label { text: "BPM  --.-       PITCH  +0.0%"; color: root.muted; font.pixelSize: 9 }
            RowLayout {
                Button { text: "LOAD FILE"; Layout.fillWidth: true; onClicked: fileDialog.open() }
                Button {
                    text: (deckIndex === 0 ? audioEngine.deckAPlaying : audioEngine.deckBPlaying) ? "PAUSE" : "PLAY"
                    Layout.fillWidth: true; highlighted: true
                    onClicked: audioEngine.playPause(deckIndex)
                }
                Button { text: "STOP"; Layout.fillWidth: true; onClicked: audioEngine.stop(deckIndex) }
            }
            Slider {
                Layout.fillWidth: true
                from: 0
                to: Math.max(1, deckIndex === 0 ? audioEngine.deckADuration : audioEngine.deckBDuration)
                value: deckIndex === 0 ? audioEngine.deckAPosition : audioEngine.deckBPosition
                onMoved: audioEngine.setPosition(deckIndex, value)
            }
            Label { text: "LOCAL AUDIO • VIDEO YOUTUBE SEPARATO"; color: root.muted; font.pixelSize: 8 }
            FileDialog {
                id: fileDialog
                title: deckIndex === 0 ? "Carica audio nel Deck A" : "Carica audio nel Deck B"
                fileMode: FileDialog.OpenFile
                nameFilters: ["File audio (*.mp3 *.wav *.aiff *.m4a *.aac *.flac *.ogg)", "Tutti i file (*)"]
                onAccepted: audioEngine.loadTrack(deckIndex, selectedFile.toLocalFile())
            }
        }
    }

    component MixerSurface: Rectangle {
        color: "#20242b"; border.color: root.edge; radius: 4
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 8
            Label { text: "MIXER"; color: "white"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
            Repeater {
                model: ["GAIN", "HIGH", "MID", "LOW"]
                delegate: ColumnLayout {
                    required property string modelData
                    Label { text: modelData; color: root.muted; font.pixelSize: 9 }
                    Slider { Layout.fillWidth: true; value: 0.5 }
                }
            }
            Item { Layout.fillHeight: true }
            Label { text: "CROSSFADER"; color: root.muted; font.pixelSize: 9 }
            Slider { Layout.fillWidth: true; value: 0.5; onMoved: audioEngine.setCrossfader(value); Component.onCompleted: audioEngine.setCrossfader(value) }
            Button { text: "MASTER"; Layout.fillWidth: true; onClicked: audioEngine.setCrossfader(0.5) }
        }
    }

    component DockPanel: Rectangle {
        required property string heading
        required property string contentText
        color: "#222730"; radius: 4; border.color: root.edge
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 8
            Label { text: heading; color: "white"; font.bold: true; font.pixelSize: 10 }
            Label { text: contentText; color: root.muted; font.pixelSize: 9; lineHeight: 1.5 }
        }
    }

    component WaveDisplay: Rectangle {
        required property color accent
        color: "#0b0e12"; radius: 2
        Canvas {
            anchors.fill: parent
            onPaint: {
                var ctx=getContext("2d"); ctx.clearRect(0,0,width,height); ctx.fillStyle=accent
                for (var x=0; x<width; x+=3) {
                    var h=3+Math.abs(Math.sin(x*.11)*Math.sin(x*.027)*Math.cos(x*.041))*height*.88
                    ctx.fillRect(x,(height-h)/2,2,h)
                }
            }
        }
    }
}
