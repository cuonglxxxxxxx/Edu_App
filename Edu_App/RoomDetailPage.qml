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
    property string room_code: "" 
    property int total_time: backEnd.room_detail.total_time
    property int number_of_questions: backEnd.room_detail.number_of_questions
    property int time_remain:backEnd.room_detail.time_remain
    property int isStoped: backEnd.room_detail.isStoped || 0
    property int isOwner: backEnd.room_detail.is_owner || 0
    property int roomStatus: backEnd.room_detail.status || 0
    property int isCompleted: backEnd.room_detail.completed || 0
    property string openTime: backEnd.room_detail.open || ""
    property string closeTime: backEnd.room_detail.close || ""

    Component.onCompleted: {
        backEnd.room_details(room_id)
    }

    Connections {
        target: backEnd
        function onRoomDetailChanged() {
            var detail = backEnd.room_detail
            console.log("Room Detail Updated:", JSON.stringify(detail))
            
            roomDetailPage.total_time = detail.total_time
            roomDetailPage.number_of_questions = detail.number_of_questions
            roomDetailPage.isStoped = detail.isStoped
            roomDetailPage.time_remain = detail.time_remain
            roomDetailPage.isOwner = detail.is_owner || 0
            roomDetailPage.roomStatus = detail.status || 0
            roomDetailPage.isCompleted = detail.completed || 0
            roomDetailPage.openTime = detail.open || ""
            roomDetailPage.closeTime = detail.close || ""
            
            if (detail.room_code !== undefined) {
                roomDetailPage.room_code = detail.room_code
            }
        }
    }

    background: Rectangle { color: "#E8F3FF" }

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 30
        width: 600

        Text {
            text: "CHI TIẾT PHÒNG THI"
            font.pixelSize: 32
            font.bold: true
            color: "#2E3A59"
            Layout.alignment: Qt.AlignHCenter
        }

        // Info Card
        Rectangle {
            Layout.fillWidth: true
            height: 250
            color: "white"
            radius: 15
            border.color: "#DDD"
            border.width: 1
            
            GridLayout {
                anchors.centerIn: parent
                columns: 2
                rowSpacing: 20
                columnSpacing: 20

                // Row 1: Mã phòng
                Text { 
                    text: "Mã phòng:"
                    font.pixelSize: 20
                    color: "#555"
                    font.bold: true
                }
                RowLayout {
                    spacing: 10
                    Text { 
                        text: room_code !== "" ? room_code : room_id
                        font.pixelSize: 24
                        font.bold: true
                        color: "#1565C0"
                    }
                    Button {
                        text: "Sao chép"
                        font.pixelSize: 12
                        Layout.preferredHeight: 30
                        onClicked: {
                            var code = (room_code !== "" ? room_code : room_id)
                            backEnd.copyToClipboard(code)
                            text = "Đã chép!"
                            restoreTimer.start()
                        }
                        Timer {
                            id: restoreTimer
                            interval: 2000
                            onTriggered: parent.text = "Sao chép"
                        }
                    }
                }

                // Row 2: Thời gian
                Text { 
                    text: "Thời gian:"
                    font.pixelSize: 20
                    color: "#555"
                    font.bold: true
                }
                Text {
                    text: {
                        var h = Math.floor(total_time / 3600);
                        var m = Math.floor((total_time % 3600) / 60);
                        var s = total_time % 60;
                        var timeStr = (h > 0 ? (h < 10 ? "0" + h : h) + ":" : "") + 
                                      (m < 10 ? "0" + m : m) + ":" + 
                                      (s < 10 ? "0" + s : s);
                        return timeStr + " phút"; // Hoặc hiển thị theo format
                    }
                    font.pixelSize: 20
                    color: "#333"
                }

                // Row 3: Số câu hỏi
                Text { 
                    text: "Số câu hỏi:"
                    font.pixelSize: 20
                    color: "#555"
                    font.bold: true
                }
                Text {
                    text: number_of_questions + " câu"
                    font.pixelSize: 20
                    color: "#333"
                }

                // Row 4: Trạng thái
                Text { 
                    text: "Trạng thái:"
                    font.pixelSize: 20
                    color: "#555"
                    font.bold: true
                }
                Rectangle {
                    width: 140; height: 30; radius: 15
                    color: roomStatus === 0 ? "#FFA000" : (roomStatus === 1 ? "#4CAF50" : "#F44336")
                    Text {
                        anchors.centerIn: parent
                        text: roomStatus === 0 ? "CHƯA BẮT ĐẦU" : (roomStatus === 1 ? "ĐANG DIỄN RA" : "ĐÃ KẾT THÚC")
                        color: "white"; font.pixelSize: 14; font.bold: true
                    }
                }

                // Row 5: Lịch thi
                Text { 
                    text: "Lịch thi:"
                    font.pixelSize: 20
                    color: "#555"
                    font.bold: true
                }
                Column {
                    Text { text: "Mở: " + openTime; font.pixelSize: 16; color: "#333" }
                    Text { text: "Đóng: " + closeTime; font.pixelSize: 16; color: "#333" }
                }
            }
        }

        // Action Buttons
        ColumnLayout {
            Layout.fillWidth: true
            spacing: 15

            // MenuButton {
            //     Layout.fillWidth: true
            //     text: "Tiếp tục thi"
            //     visible: isStoped === 1 && roomStatus === 1
            //     onClick: {
            //         backEnd.resume_test(room_id)
            //         stackView.push("ExamPage.qml", {
            //             "stackView": stackView,
            //             "room_id": room_id,
            //             "time_remain": time_remain,
            //             "total_time": total_time,
            //             "number_of_questions": number_of_questions,
            //             "backEnd": backEnd
            //         })
            //     }
            // }

            MenuButton {
                Layout.fillWidth: true
                text: isCompleted === 1 ? "Bạn đã hoàn thành bài thi" : (isStoped === 1 ? "Thi lại từ đầu" : "Bắt đầu thi")
                buttonColor: (roomStatus === 1 && isCompleted === 0) ? "#6fda9c" : "#BDBDBD"
                enabled: roomStatus === 1 && isCompleted === 0
                onClick: {
                    if (isCompleted === 1) return;
                    if (roomStatus !== 1) {
                        notifyErrPopup.popMessage = roomStatus === 0 ? "Phòng chưa đến giờ mở" : "Phòng đã đóng"
                        notifyErrPopup.open()
                        return
                    }
                    backEnd.start_test(room_id)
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

            // Text thông báo nếu chưa đến giờ
            Text {
                text: "Phòng thi chỉ mở từ " + openTime
                color: "#F44336"
                font.italic: true
                visible: roomStatus === 0
                Layout.alignment: Qt.AlignHCenter
            }

            // Nút xem thống kê (chỉ hiện với người tạo phòng)
            MenuButton {
                Layout.fillWidth: true
                text: "Xem thống kê"
                buttonColor: "#9C27B0"
                visible: isOwner === 1
                onClick: {
                    stackView.push("RoomStatisticsPage.qml", {
                        "stackView": stackView,
                        "room_id": room_id,
                        "room_code": room_code,
                        "backEnd": backEnd
                    })
                }
            }

            MenuButton {
                Layout.fillWidth: true
                text: "Quay lại"
                buttonColor: "#757575"
                onClick: stackView.pop()
            }
        }
    }
}
