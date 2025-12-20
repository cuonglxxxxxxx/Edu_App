import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import QtQuick.Dialogs 1.2
import Edu_App.BackEnd 1.0

Page {
    id: createRoomPage
    width: 1280
    height: 960

    property BackEnd backEnd

    background: Rectangle { color: "#E8F3FF" }

    Column {
        id: roomColumn
        spacing: 20
        anchors.centerIn: parent

        // ===== Title =====
        Text {
            text: "TẠO PHÒNG THI"
            font.pixelSize: 30
            font.bold: true
            color: "black"
            horizontalAlignment: Text.AlignHCenter
        }

        // ===== [NEW] Room Type (Public/Private) =====
        ComboBox {
            id: typeCombo
            width: 400
            height: 40
            font.pixelSize: 16

            // Index 0: Công khai, Index 1: Riêng tư
            model: ["Công khai (Public)", "Riêng tư (Private)"]
            currentIndex: 0 // Mặc định là Public

            background: Rectangle {
                color: "white"
                border.color: parent.pressed ? "#3A86FF" : "#CCCCCC"
                border.width: 1
                radius: 5
            }
        }

        // ===== Number of Questions =====
        TextField {
            id: inputQuestions
            placeholderText: "Số câu hỏi"
            width: 400
            height: 40
            font.pixelSize: 16
            inputMethodHints: Qt.ImhDigitsOnly

            background: Rectangle {
                color: "white"
                border.color: inputQuestions.activeFocus ? "#3A86FF" : "#CCCCCC"
                border.width: 1
                radius: 5
            }
        }

        // ===== Total Time =====
        TextField {
            id: inputTotalTime
            placeholderText: "Tổng thời gian (phút)"
            width: 400
            height: 40
            font.pixelSize: 16
            inputMethodHints: Qt.ImhDigitsOnly

            background: Rectangle {
                color: "white"
                border.color: inputTotalTime.activeFocus ? "#3A86FF" : "#CCCCCC"
                border.width: 1
                radius: 5
            }
        }

        // ===== Create Room Button =====
        MenuButton {
            text: "Tạo phòng"
            width: 400

            onClicked: {
                // 1. Kiểm tra input rỗng
                if (inputQuestions.text === "" || inputTotalTime.text === "") {
                    notifyErrPopup.popMessage = "Vui lòng nhập đầy đủ thông tin"
                    notifyErrPopup.open()
                    return
                }

                // 2. Ép kiểu số
                var questions = parseInt(inputQuestions.text)
                var totalTime = parseInt(inputTotalTime.text)

                if (questions <= 0 || totalTime <= 0) {
                    notifyErrPopup.popMessage = "Giá trị nhập không hợp lệ"
                    notifyErrPopup.open()
                    return
                }

                // 3. [NEW] Xác định isPublic (String)
                // Nếu chọn dòng đầu (index 0) là "1", dòng sau là "0"
                var isPublicStr = (typeCombo.currentIndex === 0) ? "1" : "0"

                // 4. Hiển thị popup loading
                waitPopup.popMessage = "Đang tạo phòng..."
                waitPopup.open()

                // 5. Gọi hàm C++ với tham số mới
                // void new_room(QString isPublic, int number_of_questions, int total_time)
                act = "new_room"
                backEnd.new_room(isPublicStr, questions, totalTime)
            }
        }

        // ===== Back Button =====
        MenuButton {
            text: "Quay lại"
            width: 400
            onClicked: stackView.pop()
        }
    }
}
