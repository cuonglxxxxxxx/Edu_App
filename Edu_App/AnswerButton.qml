// AnswerButton.qml
import QtQuick 2.12
import QtQuick.Controls 2.5

Rectangle {
    id: root
    width: 480
    height: 50
    radius: 8

    // Trạng thái khi được chọn
    property bool selected: false

    color: selected ? "#1B4FFF" : "#0A0F1F"
    border.width: 2
    border.color: selected ? "#88B4FF" : "#00D1FF"

    property string text: ""
    signal clicked()

    Text {
        anchors.centerIn: parent
        text: root.text
        font.bold: true
        font.pointSize: 15
        color: selected ? "yellow" : "white"
    }

    MouseArea {
        anchors.fill: parent
        onClicked: root.clicked()
    }
}
