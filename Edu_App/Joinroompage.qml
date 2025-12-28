import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12

Page {
    id: joinRoomPage
    width: 1280
    height: 960
    property var backEnd 
    background: Rectangle { color: "#E8F3FF" }

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 25
        width: 400

        Text {
            text: "NHẬP MÃ CODE PHÒNG"
            font.pixelSize: 26
            font.bold: true
            Layout.alignment: Qt.AlignHCenter
        }

        TextField {
            id: txtRoomCode 
            placeholderText: "Ví dụ: 87N5516Z"
            Layout.fillWidth: true
            Layout.preferredHeight: 50
            font.pixelSize: 18
            horizontalAlignment: Text.AlignHCenter
            selectByMouse: true
            
            // Tự động viết hoa code khi nhập
            inputMethodHints: Qt.ImhUppercaseOnly
            onTextChanged: text = text.toUpperCase()

            background: Rectangle {
                color: "white"
                radius: 10
                border.color: parent.activeFocus ? "#2196F3" : "#bdc3c7"
                border.width: 2
            }

            // Bấm Enter thì kích hoạt nút luôn
            onAccepted: btnJoin.clicked()
        }

        // Nút xác nhận vào phòng
        Button {
            id: btnJoin
            text: "Vào Phòng"
            Layout.fillWidth: true
            Layout.preferredHeight: 50
            
            contentItem: Text {
                text: parent.text
                font.pixelSize: 18
                font.bold: true
                color: "white"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            background: Rectangle {
                // [ĐÃ SỬA LỖI] Thay txtRoomId thành txtRoomCode
                color: txtRoomCode.text.length > 0 ? "#4CAF50" : "#95a5a6"
                radius: 10
            }
            
            // [ĐÃ SỬA LỖI] Thay txtRoomId thành txtRoomCode
            enabled: txtRoomCode.text.length > 0
            
            onClicked: {
                var codeInput = txtRoomCode.text.trim()
                console.log("Checking Code: " + codeInput)
                
                // 1. Gọi hàm tìm ID từ Code (Hàm này phải có bên C++ backend.cpp)
                var foundId = backEnd.checkRoomCode(codeInput)

                if (foundId !== "") {
                    console.log("Tìm thấy phòng! Code: " + codeInput + " -> ID: " + foundId)
                    
                    // 2. Gọi API lấy chi tiết phòng để cập nhật dữ liệu (quan trọng)
                    backEnd.room_details(foundId)

                    // 3. Chuyển trang và truyền ID (RoomDetailPage dùng ID để start test)
                    stackView.push("RoomDetailPage.qml", { 
                        "backEnd": backEnd,
                        "room_id": foundId 
                    })
                } else {
                    console.log("Không tìm thấy phòng với mã: " + codeInput)
                    errorPopup.open()
                }
            }
        }

        // Nút quay lại
        Button {
            text: "Quay lại Menu"
            Layout.fillWidth: true
            Layout.preferredHeight: 50
            flat: true

            contentItem: Text {
                text: parent.text
                font.pixelSize: 16
                color: "#555"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            
            onClicked: stackView.pop()
        }
    }

    // Popup thông báo lỗi
    Dialog {
        id: errorPopup
        title: "Lỗi"
        x: (parent.width - width) / 2
        y: (parent.height - height) / 2
        modal: true
        standardButtons: Dialog.Ok

        contentItem: Text {
            text: "Không tìm thấy phòng!\nVui lòng kiểm tra lại mã Code."
            font.pixelSize: 16
            color: "red"
            padding: 20
            width: 300
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
        }
    }
}