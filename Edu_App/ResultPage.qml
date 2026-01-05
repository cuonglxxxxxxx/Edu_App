import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import QtQuick.Dialogs 1.2
import Edu_App.BackEnd 1.0

Page {
    id: resultPage
    width: 1280
    height: 960

    // Nhận backend + tổng số câu từ ExamPage
    property var stackView
    property BackEnd backEnd
    property int room_id: 0
    property int totalQuestions: 0   // nhận từ push()

    background: Rectangle { color: "#E8F3FF" }

    Column {
        spacing: 30
        anchors.centerIn: parent

        Text {
            text: "KẾT QUẢ BÀI THI"
            font.pixelSize: 32
            font.bold: true
            color: "black"
            horizontalAlignment: Text.AlignHCenter
        }

        Text {
            text: "Điểm đạt được: " + backEnd.point + " / " + totalQuestions
            font.pixelSize: 28
            font.bold: true
            color: "black"
            horizontalAlignment: Text.AlignHCenter
        }

        MenuButton {
            width: 400
            text: "Về trang chủ"
            onClicked: {
                // Cập nhật lại thông tin phòng để thấy trạng thái "Đã hoàn thành"
                if (room_id > 0) {
                    backEnd.room_details(String(room_id))
                }
                stackView.pop() 
            }
        }
    }
}
