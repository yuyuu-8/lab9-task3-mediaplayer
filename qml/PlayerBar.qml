import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Pane {
    id: bar
    padding: 8

    property string nothingLabel: "Nothing playing"
    signal nextRequested()
    signal prevRequested()

    function fmt(ms) {
        if (ms <= 0)
            return "0:00"
        var total = Math.floor(ms / 1000)
        var m = Math.floor(total / 60)
        var s = total % 60
        return m + ":" + (s < 10 ? "0" + s : s)
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 4

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Rectangle {
                width: 40
                height: 40
                radius: 6
                color: media.hasTrack ? "#6750A4" : "#9E9E9E"
                // Анимация пульсации обложки во время воспроизведения.
                SequentialAnimation on opacity {
                    running: media.playing
                    loops: Animation.Infinite
                    NumberAnimation { from: 1.0; to: 0.5; duration: 700 }
                    NumberAnimation { from: 0.5; to: 1.0; duration: 700 }
                }
            }
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 0
                Label {
                    text: media.hasTrack ? media.currentTitle : bar.nothingLabel
                    font.bold: true
                    elide: Label.ElideRight
                    Layout.fillWidth: true
                }
                Label {
                    text: media.hasTrack ? media.currentArtist : ""
                    opacity: 0.7
                    elide: Label.ElideRight
                    Layout.fillWidth: true
                }
            }
            ToolButton { text: "⏮"; onClicked: bar.prevRequested() }
            ToolButton {
                text: media.playing ? "⏸" : "▶"
                enabled: media.hasTrack
                onClicked: media.togglePlay()
            }
            ToolButton { text: "⏭"; onClicked: bar.nextRequested() }
            ToolButton { text: "⏹"; onClicked: media.stop() }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8
            Label { text: bar.fmt(media.position) }
            Slider {
                Layout.fillWidth: true
                from: 0
                to: media.duration > 0 ? media.duration : 1
                value: media.position
                onMoved: media.seek(value)
            }
            Label { text: bar.fmt(media.duration) }
            Label { text: "\u{1F50A}" }
            Slider {
                Layout.preferredWidth: 100
                from: 0
                to: 1
                value: media.volume
                onMoved: {
                    media.volume = value
                    appSettings.volume = value
                }
            }
        }
    }
}
