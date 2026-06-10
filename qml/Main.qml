import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ApplicationWindow {
    id: win
    width: 960
    height: 640
    visible: true
    title: qsTr("Media Player")

    readonly property bool wide: width >= 700
    property int pageIndex: 0
    property var currentModel: null
    property int currentRow: -1

    function playFrom(playlist, row) {
        currentModel = playlist
        currentRow = row
        var t = playlist.get(row)
        if (t && t.filePath)
            media.playTrack(t.filePath, t.title, t.artist)
    }
    function playNext() {
        if (currentModel && currentRow + 1 < currentModel.count())
            playFrom(currentModel, currentRow + 1)
    }
    function playPrev() {
        if (currentModel && currentRow > 0)
            playFrom(currentModel, currentRow - 1)
    }

    FolderDialog {
        id: folderDialog
        onAccepted: {
            var added = library.scanFolder(selectedFolder)
            appSettings.lastFolder = selectedFolder
            toast.show(qsTr("Added tracks: ") + added)
        }
    }

    Connections {
        target: media
        function onErrorOccurred(message) {
            toast.show(qsTr("Playback error: ") + message)
        }
    }

    header: ToolBar {
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 8
            anchors.rightMargin: 8
            ToolButton {
                text: "\u{1F4C2}"
                onClicked: folderDialog.open()
            }
            Label {
                text: win.title
                font.bold: true
                elide: Label.ElideRight
                horizontalAlignment: Qt.AlignHCenter
                Layout.fillWidth: true
            }
            ToolButton { text: "RU"; onClicked: lang.setLanguage("ru") }
            ToolButton { text: "EN"; onClicked: lang.setLanguage("en") }
            ToolButton { text: "BE"; onClicked: lang.setLanguage("be") }
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Pane {
            visible: win.wide
            Layout.preferredWidth: 170
            Layout.fillHeight: true
            padding: 8
            ColumnLayout {
                anchors.fill: parent
                spacing: 4
                Button {
                    text: qsTr("Library")
                    flat: true
                    highlighted: win.pageIndex === 0
                    Layout.fillWidth: true
                    onClicked: win.pageIndex = 0
                }
                Button {
                    text: qsTr("Favorites")
                    flat: true
                    highlighted: win.pageIndex === 1
                    Layout.fillWidth: true
                    onClicked: win.pageIndex = 1
                }
                Item { Layout.fillHeight: true }
            }
        }

        StackLayout {
            currentIndex: win.pageIndex
            Layout.fillWidth: true
            Layout.fillHeight: true

            TrackListView {
                playlist: library
                emptyText: qsTr("No tracks. Open a folder.")
                onActivated: (row) => win.playFrom(library, row)
            }
            TrackListView {
                playlist: favorites
                emptyText: qsTr("No favorites yet")
                onActivated: (row) => win.playFrom(favorites, row)
            }
        }
    }

    footer: ColumnLayout {
        spacing: 0
        PlayerBar {
            Layout.fillWidth: true
            nothingLabel: qsTr("Nothing playing")
            onNextRequested: win.playNext()
            onPrevRequested: win.playPrev()
        }
        TabBar {
            visible: !win.wide
            Layout.fillWidth: true
            currentIndex: win.pageIndex
            onCurrentIndexChanged: win.pageIndex = currentIndex
            TabButton { text: qsTr("Library") }
            TabButton { text: qsTr("Favorites") }
        }
    }

    Popup {
        id: toast
        function show(msg) {
            label.text = msg
            open()
            hideTimer.restart()
        }
        y: parent.height - 140
        x: (parent.width - width) / 2
        modal: false
        focus: false
        closePolicy: Popup.NoAutoClose
        background: Rectangle { color: "#333333"; radius: 8 }
        contentItem: Label { id: label; color: "white"; padding: 8 }
        Timer { id: hideTimer; interval: 2000; onTriggered: toast.close() }
    }
}
