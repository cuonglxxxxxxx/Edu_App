import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: examPage
    width: 1280
    height: 960

    property var stackView
    property BackEnd backEnd

    property int total_time
    property int number_of_questions: 0
    property int totalQuestions: number_of_questions
    property int time_remain
    property int room_id

    property string chosenAnswer: ""
    property int selectedIndex: 1

    background: Rectangle { color: "#E8F3FF" }

    Component.onCompleted: {
        console.log("=== [START] ExamPage Loaded ===")
        selectedIndex = 1
        countDownTimer.start()
    }

    Row {
        anchors.fill: parent
        anchors.margins: 40
        spacing: 40
        Column {
            width: 200
            spacing: 20

            // Giữ nguyên logic CountDown của bạn
            CountDown {
                id: countDownTimer
                width: 200
                height: 120
                backEnd: examPage.backEnd
                time: time_remain
                totalTime: total_time
                onTimeout: {
                    console.log("TIMEOUT! Auto-submitting test...")
                    timeoutPopup.open()
                }
            }

            Text {
                text: "Danh sách câu hỏi"
                font.pixelSize: 22
                font.bold: true
                color: "black"
            }

            Grid {
                id: questionGrid
                columns: 3
                spacing: 10

                Repeater {
                    model: totalQuestions
                    Rectangle {
                        width: 50; height: 50; radius: 6
                        color: (selectedIndex === index + 1) ? "#3A86FF" : "white"
                        border.width: 1; border.color: "#888"

                        Text {
                            anchors.centerIn: parent
                            text: index + 1
                            font.pixelSize: 18
                            color: (selectedIndex === index + 1) ? "white" : "black"
                        }

                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                console.log("--- Clicked Question Index:", index + 1, "---")
                                selectedIndex = index + 1

                                backEnd.choiceQuestion(String(selectedIndex))
                            }
                        }
                    }
                }
            }
            Connections {
                    target: backEnd

                    // Hàm này tự động chạy khi C++ gọi emit userAnswerChanged()
                    function onUserAnswerChanged() {
                        var serverAns = backEnd.userAnswer
                        console.log("Async Update: Server sent answer =", serverAns)

                        if (serverAns === " " || serverAns === "") {
                            chosenAnswer = ""
                        } else {
                            chosenAnswer = serverAns
                        }
                    }
                }
        }

        Column {
            spacing: 20
            width: 900

            Text {
                text: backEnd.question
                font.pixelSize: 26
                wrapMode: Text.Wrap
                color: "black"
                width: parent.width
            }

            // Các nút AnswerButton giữ nguyên, tự động highlight theo biến chosenAnswer
            AnswerButton {
                id: answerA
                text: "A. " + backEnd.a
                width: parent.width
                selected: chosenAnswer === "A"
                onClicked: {
                    chosenAnswer = "A"
                    console.log("User selected: A")
                }
            }

            AnswerButton {
                id: answerB
                text: "B. " + backEnd.b
                width: parent.width
                selected: chosenAnswer === "B"
                onClicked: {
                    chosenAnswer = "B"
                    console.log("User selected: B")
                }
            }

            AnswerButton {
                id: answerC
                text: "C. " + backEnd.c
                width: parent.width
                selected: chosenAnswer === "C"
                onClicked: {
                    chosenAnswer = "C"
                    console.log("User selected: C")
                }
            }

            AnswerButton {
                id: answerD
                text: "D. " + backEnd.d
                width: parent.width
                selected: chosenAnswer === "D"
                onClicked: {
                    chosenAnswer = "D"
                    console.log("User selected: D")
                }
            }

            MenuButton {
                text: "Nộp câu trả lời"
                width: 300
                // Logic cũ: luôn hiện. Logic thêm: chỉ enabled khi đã chọn.
                enabled: chosenAnswer !== ""
                background: Rectangle {
                    radius: 8
                    border.width: 2
                    border.color: "#00D1FF"
                    color: parent.enabled ? "#28a745" : "#555555"
                }
                onClicked: {
                    console.log("Submitting Answer:", chosenAnswer, "for Question:", selectedIndex)
                    backEnd.choiceAnswer(chosenAnswer)
                }
            }

            Item { height: 20; width: 1 }

            MenuButton {
                text: "Nộp bài thi"
                width: 300
                onClicked: {
                    console.log("Action: End Test")
                    countDownTimer.stop()
                    backEnd.endTest()
                    stackView.replace("ResultPage.qml", {
                        "stackView": stackView,
                        "backEnd": backEnd,
                        "room_id": room_id,
                        "totalQuestions": number_of_questions
                    })
                }
            }

            // MenuButton {
            //     text: "Tạm dừng"
            //     width: 300
            //     onClicked: {
            //         console.log("Action: Stop Test (Pause)")
            //         countDownTimer.stop()
            //         backEnd.stopTest(countDownTimer.time)
            //         stackView.pop()
            //     }
            // }
        }
    }
    Popup {
        id: timeoutPopup
        width: 300
        height: 200
        anchors.centerIn: parent
        modal: true
        closePolicy: Popup.NoAutoClose // Không cho đóng bằng cách click ra ngoài
        
        background: Rectangle {
            color: "white"
            radius: 10
            border.color: "#F44336"
            border.width: 2
        }
        
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 15
            
            Text {
                text: "HẾT GIỜ!"
                font.bold: true
                font.pixelSize: 24
                color: "#F44336"
                Layout.alignment: Qt.AlignHCenter
            }
            
            Text {
                text: "Thời gian làm bài đã kết thúc.\nHệ thống sẽ nộp bài tự động."
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 16
                Layout.fillWidth: true
            }
            
            Button {
                text: "Xem kết quả"
                highlighted: true
                Layout.fillWidth: true
                Layout.preferredHeight: 40
                onClicked: {
                    timeoutPopup.close()
                    backEnd.endTest()
                    stackView.replace("ResultPage.qml", {
                        "stackView": stackView,
                        "backEnd": backEnd,
                        "room_id": room_id,
                        "totalQuestions": number_of_questions
                    })
                }
            }
        }
    }
}
