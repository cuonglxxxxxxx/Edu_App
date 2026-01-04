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
                height: 100
                radius: 10
                color: "white"
                border.width: 1
                border.color: "#CCCCCC"

                // ==== TEXT INFO (BÊN TRÁI) ====
                Column {
                    spacing: 5
                    anchors.left: parent.left
                    anchors.leftMargin: 15
                    anchors.verticalCenter: parent.verticalCenter

                    Row {
                        spacing: 20
                        Text { text: "Phòng: " + modelData.code; font.pixelSize: 18; font.bold: true; color: "#2E3A59" }
                        Rectangle {
                            width: 100; height: 24; radius: 12
                            color: modelData.status === "0" ? "#FFA000" : (modelData.status === "1" ? "#4CAF50" : "#757575")
                            Text {
                                anchors.centerIn: parent
                                text: modelData.status === "0" ? "Chưa mở" : (modelData.status === "1" ? "Đang mở" : "Đã đóng")
                                color: "white"; font.pixelSize: 12; font.bold: true
                            }
                        }
                    }
                    
                    Row {
                        spacing: 15
                        Text { text: "Câu hỏi: " + modelData.questions; font.pixelSize: 14; color: "#666" }
                        Text { text: modelData.isPublic === "1" ? "Công khai" : "Riêng tư"; font.pixelSize: 14; color: "#666" }
                        Text { text: modelData.isOwner ? "Chủ phòng" : ""; font.pixelSize: 14; font.bold: true; color: "#3A86FF"; visible: modelData.isOwner }
                    }

                    Text { 
                        text: "Lịch: " + modelData.open + " - " + modelData.close
                        font.pixelSize: 12; color: "#888" 
                    }
                }

                // ==== BUTTON DETAILS (BÊN PHẢI) ====
                Rectangle {
                    id: detailBtn
                    width: 100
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
