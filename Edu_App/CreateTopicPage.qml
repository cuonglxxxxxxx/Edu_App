import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: createTopicPage
    width: 1280
    height: 960

    property BackEnd backEnd
    
    // Model lưu danh sách câu hỏi đang soạn thảo
    ListModel { id: questionModel }

    background: Rectangle { color: "#F0F2F5" }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 20

        // HEADER: THÔNG TIN TOPIC
        Rectangle {
            Layout.fillWidth: true
            height: 100
            color: "white"
            radius: 10
            border.color: "#DDD"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 20

                Text { text: "Tên chủ đề:"; font.bold: true; font.pixelSize: 16 }
                TextField { 
                    id: topicNameInput
                    Layout.fillWidth: true
                    placeholderText: "Nhập tên chủ đề mới..."
                    font.pixelSize: 16
                    selectByMouse: true
                }

                CheckBox {
                    id: isPublicCheck
                    text: "Công khai (Public)"
                    font.pixelSize: 16
                }
            }
        }

        // BODY: SOẠN THẢO CÂU HỎI
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 20

            // Cột Trái: Form nhập câu hỏi
            Rectangle {
                Layout.fillHeight: true
                Layout.preferredWidth: parent.width * 0.4
                color: "white"
                radius: 10
                border.color: "#DDD"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 15
                    spacing: 15

                    Text { text: "Thêm câu hỏi mới"; font.bold: true; font.pixelSize: 18; color: "#2E3A59" }

                    TextArea {
                        id: qContent
                        Layout.fillWidth: true
                        Layout.preferredHeight: 100
                        placeholderText: "Nội dung câu hỏi..."
                        background: Rectangle { border.color: "#CCC"; radius: 5 }
                        selectByMouse: true
                        wrapMode: Text.WordWrap
                    }

                    GridLayout {
                        columns: 2
                        Layout.fillWidth: true
                        rowSpacing: 10
                        columnSpacing: 10

                        TextField { id: optA; placeholderText: "Đáp án A"; Layout.fillWidth: true; selectByMouse: true }
                        TextField { id: optB; placeholderText: "Đáp án B"; Layout.fillWidth: true; selectByMouse: true }
                        TextField { id: optC; placeholderText: "Đáp án C"; Layout.fillWidth: true; selectByMouse: true }
                        TextField { id: optD; placeholderText: "Đáp án D"; Layout.fillWidth: true; selectByMouse: true }
                    }

                    RowLayout {
                        Text { text: "Đáp án đúng:"; font.bold: true }
                        ComboBox {
                            id: correctAns
                            model: ["A", "B", "C", "D"]
                            Layout.preferredWidth: 100
                        }
                    }

                    Button {
                        text: "Thêm vào danh sách"
                        Layout.fillWidth: true
                        highlighted: true
                        onClicked: {
                            // Validate
                            if (qContent.text === "" || optA.text === "" || optB.text === "") {
                                // Simple validation
                                return
                            }

                            questionModel.append({
                                "content": qContent.text,
                                "a": optA.text,
                                "b": optB.text,
                                "c": optC.text,
                                "d": optD.text,
                                "correct": correctAns.currentText
                            })

                            // Reset form
                            qContent.text = ""
                            optA.text = ""
                            optB.text = ""
                            optC.text = ""
                            optD.text = ""
                            correctAns.currentIndex = 0
                            qContent.forceActiveFocus()
                        }
                    }
                    
                    Item { Layout.fillHeight: true } // Spacer
                }
            }

            // Cột Phải: Danh sách đã nhập
            Rectangle {
                Layout.fillHeight: true
                Layout.fillWidth: true
                color: "white"
                radius: 10
                border.color: "#DDD"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 15
                    
                    Text { 
                        text: "Danh sách câu hỏi (" + questionModel.count + ")"
                        font.bold: true
                        font.pixelSize: 18
                        color: "#2E3A59"
                    }

                    ListView {
                        id: qList
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        model: questionModel
                        spacing: 10

                        delegate: Rectangle {
                            width: qList.width
                            height: 80
                            color: "#F9F9F9"
                            radius: 5
                            border.color: "#EEE"

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 10
                                spacing: 10

                                Text { 
                                    text: (index + 1)
                                    font.bold: true
                                    font.pixelSize: 16
                                    color: "#555"
                                }

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    Text { 
                                        text: model.content
                                        font.bold: true
                                        elide: Text.ElideRight
                                        Layout.fillWidth: true
                                    }
                                    Text { 
                                        text: "Đúng: " + model.correct
                                        color: "green"
                                        font.bold: true
                                    }
                                }

                                Button {
                                    text: "Xóa"
                                    flat: true
                                    onClicked: questionModel.remove(index)
                                }
                            }
                        }
                    }
                }
            }
        }

        // FOOTER: ACTION BUTTONS
        RowLayout {
            Layout.alignment: Qt.AlignRight
            spacing: 20

            MenuButton {
                text: "Hủy bỏ"
                width: 200
                buttonColor: "#757575"
                onClick: stackView.pop()
            }

            MenuButton {
                text: "Lưu Topic"
                width: 200
                onClick: {
                    if (topicNameInput.text === "") {
                        // Notify error
                        return
                    }

                    // 1. Tạo Topic (Logic này cần được xử lý ở Backend để đồng bộ)
                    // Vì BackEnd.create_topic hiện tại là hàm void và không trả về ID ngay lập tức (do bất đồng bộ socket)
                    // Chúng ta cần một cơ chế để Backend nhận ID topic vừa tạo xong mới add câu hỏi.
                    
                    // Giải pháp tạm thời: Gọi hàm create_topic_with_questions (cần thêm vào backend)
                    // Hoặc gom chuỗi gửi đi như new_room
                    
                    var questionsStr = ""
                    for (var i = 0; i < questionModel.count; i++) {
                        var q = questionModel.get(i)
                        if (questionsStr !== "") questionsStr += "###"
                        questionsStr += q.content + "|" + q.a + "|" + q.b + "|" + q.c + "|" + q.d + "|" + q.correct
                    }
                    
                    backEnd.create_topic_with_questions(topicNameInput.text, isPublicCheck.checked ? 1 : 0, questionsStr)
                    stackView.pop()
                }
            }
        }
    }
}
