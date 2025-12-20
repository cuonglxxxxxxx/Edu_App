import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: roomDetailPage
    width: 1280
    height: 960

    property BackEnd backEnd
    property string room_id: ""
    property int total_time: backEnd.room_detail.total_time
    property int number_of_questions: backEnd.room_detail.number_of_questions
    property int time_remain:backEnd.room_detail.time_remain
    property int isStoped: backEnd.room_detail.isStoped

    Connections {
        target: backEnd
        function onRoomDetailChanged() {
            roomDetailPage.total_time = backEnd.room_detail.total_time
            roomDetailPage.number_of_questions = backEnd.room_detail.number_of_questions
            roomDetailPage.isStoped = backEnd.room_detail.isStoped
            roomDetailPage.time_remain = backEnd.room_detail.time_remain
        }
    }

    background: Rectangle { color: "#E8F3FF" }

    Column {
        anchors.centerIn: parent
        spacing: 20

        Text {
            text: "CHI TIẾT PHÒNG"
            font.pixelSize: 30
            font.bold: true
            color: "black"
            horizontalAlignment: Text.AlignHCenter
        }

        // ======== ROOM INFO ========
        Text {
            text: "Room ID: " + room_id
            font.pixelSize: 22
            color: "black"
        }

        Text {
            text: {
                var h = Math.floor(total_time / 3600);
                var m = Math.floor((total_time % 3600) / 60);
                var s = total_time % 60;
                var timeStr = (h < 10 ? "0" + h : h) + ":" + (m < 10 ? "0" + m : m) + ":" + (s < 10 ? "0" + s : s);
                return "Thời gian: " + timeStr;
            }
            font.pixelSize: 22
            color: "black"
        }

        Text {
            text: "Số lượng câu hỏi: " + number_of_questions
            font.pixelSize: 22
            color: "black"
        }

        MenuButton {
            width: 400
            text: "Tiếp tục"
            visible: isStoped === 1

            onClicked: {
                console.log("Tiếp tục làm bài thi...")
                // backEnd.getTimeRemain(room_id)
                backEnd.resume_test(room_id)
                stackView.push("ExamPage.qml", {
                    "stackView": stackView,
                    "room_id": room_id,
                    "time_remain": time_remain,
                    "total_time": total_time,
                    "number_of_questions": number_of_questions,
                    "backEnd": backEnd
                })
            }
        }

        MenuButton {
            width: 400
            text: "Bắt đầu" // Nếu isStoped=1 mà bấm nút này nghĩa là Chơi lại từ đầu
            onClicked: {
                // Gọi backend bắt đầu thi (Reset bài thi mới)
                // backEnd.getTimeRemain(room_id)
                backEnd.start_test(room_id)
                // Chuyển sang trang thi
                stackView.push("ExamPage.qml", {
                    "stackView": stackView,
                    "room_id": room_id,
                    "time_remain": total_time,
                    "total_time": total_time, // Đã là giây từ server
                    "number_of_questions": number_of_questions,
                    "backEnd": backEnd
                })
            }
        }

        // ======== BACK BUTTON ========
        MenuButton {
            width: 400
            text: "Back"
            onClicked: {
                stackView.pop()
            }
        }
    }
}
