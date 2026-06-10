import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root

    property var playlist
    property string emptyText: "Empty"

    signal activated(int row)

    Label {
        anchors.centerIn: parent
        visible: listView.count === 0
        text: root.emptyText
        opacity: 0.6
    }

    ListView {
        id: listView
        anchors.fill: parent
        model: root.playlist
        clip: true
        spacing: 2

        // Анимации появления/исчезновения элементов списка.
        add: Transition { NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 250 } }
        remove: Transition { NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 200 } }

        delegate: ItemDelegate {
            width: ListView.view.width
            onClicked: root.activated(index)
            contentItem: RowLayout {
                spacing: 8
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 0
                    Label {
                        text: title
                        font.bold: true
                        elide: Label.ElideRight
                        Layout.fillWidth: true
                    }
                    Label {
                        text: artist
                        opacity: 0.7
                        elide: Label.ElideRight
                        Layout.fillWidth: true
                    }
                }
                ToolButton {
                    text: favorite ? "❤" : "♡"
                    onClicked: root.playlist.toggleFavorite(index)
                }
                ToolButton {
                    text: "\u{1F5D1}"
                    onClicked: root.playlist.remove(index)
                }
            }
        }
    }
}
