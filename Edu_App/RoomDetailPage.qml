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
    property string room_code: backEnd.room_detail.code || "..." 
    
    property int total_time: backEnd.room_detail.total_time
    property int number_of_questions: backEnd.room_detail.number_of_questions
    property int time_remain: backEnd.room_detail.time_remain
    property int isStoped: backEnd.room_detail.isStoped

    Connections {
        target: backEnd
        function onRoomDetailChanged() {
            roomDetailPage.total_time = backEnd.room_detail.total_time
            roomDetailPage.number_of_questions = backEnd.room_detail.number_of_questions
            roomDetailPage.isStoped = backEnd.room_detail.isStoped
            roomDetailPage.time_remain = backEnd.room_detail.time_remain
            roomDetailPage.room_code = backEnd.room_detail.code
        }
    }

    background: Rectangle { color: "#E8F3FF" }

    Column {
        anchors.centerIn: parent
        spacing: 25

        Text {
            text: "CHI TIẾT PHÒNG THI"
            font.pixelSize: 32
            font.bold: true
            color: "#333"
            anchors.horizontalCenter: parent.horizontalCenter
        }

        // ===============================================
        // KHUNG HIỂN THỊ MÃ CODE + NÚT COPY
        // ===============================================
        Rectangle {
            id: codeBox
            width: 500
            height: 100 // Tăng chiều cao lên chút cho thoáng
            color: "white"
            radius: 15
            border.color: "#2196F3"
            border.width: 3
            visible: true 

            Column {
                anchors.centerIn: parent
                spacing: 5
                
                Text {
                    text: "MÃ PHÒNG (ROOM CODE)"
                    font.pixelSize: 14
                    color: "gray"
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                // Dùng Row để xếp Mã Code và Nút Copy nằm ngang
                Row {
                    anchors.horizontalCenter: parent.horizontalCenter
                    spacing: 15

                    // 1. Mã Code
                    Text {
                        text: room_code
                        font.pixelSize: 30
                        font.bold: true
                        color: "#2196F3"
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    // 2. Nút Copy nhỏ gọn
                    Button {
                        id: btnCopy
                        text: "Copy"
                        height: 30
                        width: 80
                        anchors.verticalCenter: parent.verticalCenter
                        
                        background: Rectangle {
                            color: btnCopy.down ? "#ddd" : "#eee"
                            radius: 5
                            border.color: "#ccc"
                        }

                        contentItem: Text {
                            text: parent.text
                            font.pixelSize: 14
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            color: "black"
                        }

                        onClicked: {
                            // Gọi hàm C++ để copy
                            backEnd.copyToClipboard(room_code)
                            
                            // Hiệu ứng phản hồi người dùng
                            var originalText = text
                            text = "Đã Copy"
                            enabled = false // Tạm khóa nút
                            
                            // Sau 1.5 giây thì trả lại trạng thái cũ
                            copyTimer.start()
                        }
                    }
                }
            }
        }
        
        // Timer để reset nút Copy
        Timer {
            id: copyTimer
            interval: 1500
            onTriggered: {
                btnCopy.text = "Copy"
                btnCopy.enabled = true
            }
        }
        
        Text {
            text: "Chia sẻ mã này để mời bạn bè vào thi cùng"
            font.pixelSize: 16
            color: "#555"
            font.italic: true
            anchors.horizontalCenter: parent.horizontalCenter
        }
        // ===============================================

        // Hiển thị thông tin
        Grid {
            columns: 2
            spacing: 20
            horizontalItemAlignment: Grid.AlignLeft
            anchors.horizontalCenter: parent.horizontalCenter

            Text { 
                text: "Thời gian làm bài:" 
                font.pixelSize: 20
                font.bold: true
            }
            Text {
                text: {
                    var h = Math.floor(total_time / 3600);
                    var m = Math.floor((total_time % 3600) / 60);
                    var s = total_time % 60;
                    var timeStr = (h < 10 ? "0" + h : h) + ":" + (m < 10 ? "0" + m : m) + ":" + (s < 10 ? "0" + s : s);
                    return timeStr;
                }
                font.pixelSize: 20
            }

            Text { 
                text: "Số lượng câu hỏi:" 
                font.pixelSize: 20
                font.bold: true
            }
            Text { 
                text: number_of_questions + " câu"
                font.pixelSize: 20
            }
        }

        Item { height: 20; width: 1 } 

        MenuButton {
            width: 400
            text: "Tiếp tục bài thi"
            visible: isStoped === 1 
            onClicked: {
                var idInt = parseInt(room_id)
                backEnd.resume_test(idInt) 
                stackView.push("ExamPage.qml", {
                    "stackView": stackView, "room_id": room_id, "time_remain": time_remain,
                    "total_time": total_time, "number_of_questions": number_of_questions, "backEnd": backEnd
                })
            }
        }

        MenuButton {
            width: 400
            text: "Bắt đầu làm bài" 
            visible: isStoped !== 1 
            onClicked: {
                var idInt = parseInt(room_id)
                if (isNaN(idInt) || idInt === 0) return
                backEnd.start_test(idInt)
                stackView.push("ExamPage.qml", {
                    "stackView": stackView, "room_id": room_id, "time_remain": total_time,
                    "total_time": total_time, "number_of_questions": number_of_questions, "backEnd": backEnd
                })
            }
        }

        MenuButton {
            width: 400
            text: "Quay lại"
            onClicked: stackView.pop()
        }
    }
}