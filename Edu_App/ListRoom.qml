import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: roomListPage
    width: 1280
    height: 960

    property BackEnd backEnd

    background: Rectangle { color: "#E8F3FF" }

    Column {
        anchors.centerIn: parent
        spacing: 20

        Text {
            text: "DANH SÁCH PHÒNG"
            font.pixelSize: 30
            font.bold: true
            color: "black"
            horizontalAlignment: Text.AlignHCenter
        }

        ListView {
            id: roomView
            width: 600
            height: 500
            spacing: 10
            clip: true

            model: backEnd.room_list

            delegate: Rectangle {
                width: roomView.width
                height: 70
                radius: 10
                color: "white"
                border.width: 1
                border.color: "#CCCCCC"

                // ==== TEXT INFO (BÊN TRÁI) ====
                Row {
                    id: infoRow
                    spacing: 20
                    anchors.left: parent.left
                    anchors.leftMargin: 15
                    anchors.verticalCenter: parent.verticalCenter

                    Text { text: "ID: " + modelData.id;       font.pixelSize: 16 }
                    Text { text: "Trạng thái: " + modelData.status; font.pixelSize: 16 }
                    Text { text: "Công khai: " + modelData.isPublic; font.pixelSize: 16 }
                    Text { text: "Người chơi: " + modelData.players; font.pixelSize: 16 }
                }

                // ==== BUTTON DETAILS (BÊN PHẢI) ====
                Rectangle {
                    id: detailBtn
                    width: 110
                    height: 40
                    radius: 8
                    color: "#3A86FF"

                    anchors.right: parent.right
                    anchors.rightMargin: 15
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        anchors.centerIn: parent
                        text: "Chi tiết"
                        color: "white"
                        font.pixelSize: 16
                        font.bold: true
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            backEnd.room_details(modelData.id)
                            stackView.push(
                                "RoomDetailPage.qml",
                                {
                                    "room_id": modelData.id,
                                    "status": modelData.status,
                                    "isPublic": modelData.isPublic,
                                    "players": modelData.players,
                                    "backEnd": backEnd
                                }
                            )
                        }
                    }
                }
            }

        }


        MenuButton {
            text: "Quay lại"
            width: 400
            onClicked: stackView.pop()
        }
    }
}
