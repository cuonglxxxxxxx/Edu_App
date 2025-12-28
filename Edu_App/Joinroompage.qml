import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12

Page {
    id: joinRoomPage
    width: 1280
    height: 960

    // Nhận biến backEnd từ MenuMain truyền sang
    property var backEnd 

    // Màu nền giống MenuMain
    background: Rectangle { color: "#E8F3FF" } 

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 25
        width: 400 // Giới hạn chiều rộng cho đẹp

        Text {
            text: "NHẬP MÃ PHÒNG THI"
            font.pixelSize: 26
            font.bold: true
            color: "black"
            Layout.alignment: Qt.AlignHCenter
        }

        // Ô nhập liệu
        TextField {
            id: txtRoomId
            placeholderText: "Ví dụ: 15"
            Layout.fillWidth: true
            Layout.preferredHeight: 50
            font.pixelSize: 18
            horizontalAlignment: Text.AlignHCenter
            selectByMouse: true
            
            background: Rectangle {
                color: "white"
                radius: 10
                border.color: parent.activeFocus ? "#2196F3" : "#bdc3c7"
                border.width: 2
            }
            
            // Bấm Enter cũng kích hoạt nút Vào phòng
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
                color: txtRoomId.text.length > 0 ? "#4CAF50" : "#95a5a6"
                radius: 10
            }
            
            enabled: txtRoomId.text.length > 0
            
            onClicked: {
                // 1. Lấy mã phòng và xóa khoảng trắng thừa (trim)
                var codeToCheck = txtRoomId.text.trim()
                
                console.log("Đang kiểm tra phòng ID: " + codeToCheck)

                // 2. Gọi C++ check logic
                // Hàm này trả về true/false và tự cập nhật biến room_detail trong C++
                var result = backEnd.joinRoomById(codeToCheck)

                if (result === true) {
                    console.log("Mã đúng -> Chuyển trang")
                    
                    // 3. Chuyển trang và TRUYỀN ID PHÒNG
                    stackView.push("RoomDetailPage.qml", { 
                        "backEnd": backEnd,
                        
                        // QUAN TRỌNG: Tên biến phải là "room_id" (có gạch dưới) 
                        // để khớp với property bên RoomDetailPage
                        "room_id": codeToCheck  
                    })
                } else {
                    console.log("Mã sai hoặc lỗi server")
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
            text: "Phòng không tồn tại hoặc ID không hợp lệ!"
            font.pixelSize: 16
            color: "red"
            padding: 20
        }
    }
}