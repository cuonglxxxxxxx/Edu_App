import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: topicQuestionsPage
    width: 1280
    height: 960

    property BackEnd backEnd
    property string topicId: ""
    property string topicName: ""
    property bool isTopicOwner: false // Mặc định là false để an toàn

    background: Rectangle { color: "#F0F2F5" }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 40
        spacing: 20

        RowLayout {
            Layout.fillWidth: true
            Text {
                text: "CHỦ ĐỀ: " + topicName
                font.pixelSize: 28
                font.bold: true
                color: "#2E3A59"
            }
            Item { Layout.fillWidth: true }
            MenuButton {
                text: "Thêm câu hỏi mới"
                width: 200
                visible: isTopicOwner // Chỉ hiện khi là chủ sở hữu
                onClick: addQuestionPopup.open()
            }
        }

        // Danh sách câu hỏi
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "white"
            radius: 10
            border.color: "#DDD"
            clip: true

            ListView {
                id: questionsListView
                anchors.fill: parent
                anchors.margins: 10
                spacing: 15
                model: backEnd.question_list

                delegate: Rectangle {
                    width: questionsListView.width
                    height: 120
                    color: "#F8F9FA"
                    radius: 8
                    border.color: "#EEE"

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 15
                        spacing: 20

                        ColumnLayout {
                            Layout.fillWidth: true
                            Text {
                                text: "Câu hỏi: " + modelData.content
                                font.bold: true
                                font.pixelSize: 16
                                wrapMode: Text.WordWrap
                                Layout.fillWidth: true
                            }
                            RowLayout {
                                spacing: 20
                                Text { text: "A: " + modelData.a; font.pixelSize: 13; color: "#555" }
                                Text { text: "B: " + modelData.b; font.pixelSize: 13; color: "#555" }
                                Text { text: "C: " + modelData.c; font.pixelSize: 13; color: "#555" }
                                Text { text: "D: " + modelData.d; font.pixelSize: 13; color: "#555" }
                            }
                            Text {
                                text: "Đáp án đúng: " + modelData.correct
                                font.bold: true
                                color: "#2E7D32"
                            }
                        }

                        RowLayout {
                            spacing: 10
                            visible: isTopicOwner // Chỉ hiện hàng nút này nếu là chủ sở hữu
                            Button {
                                text: "Sửa"
                                onClicked: {
                                    editQuestionPopup.qId = modelData.id
                                    editQuestionPopup.content = modelData.content
                                    editQuestionPopup.optA = modelData.a
                                    editQuestionPopup.optB = modelData.b
                                    editQuestionPopup.optC = modelData.c
                                    editQuestionPopup.optD = modelData.d
                                    editQuestionPopup.correct = modelData.correct
                                    editQuestionPopup.open()
                                }
                            }
                            Button {
                                text: "Xóa"
                                palette.buttonText: "red"
                                onClicked: {
                                    confirmDeleteQPopup.qId = modelData.id
                                    confirmDeleteQPopup.open()
                                }
                            }
                        }
                    }
                }
            }
        }

        MenuButton {
            text: "Quay lại"
            width: 200
            buttonColor: "#757575"
            onClick: stackView.pop()
        }
    }

    // Popup Thêm câu hỏi
    Popup {
        id: addQuestionPopup
        width: 600
        height: 500
        anchors.centerIn: parent
        modal: true
        background: Rectangle { radius: 10; border.color: "#ccc" }
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            Text { 
                text: "Thêm câu hỏi mới"
                font.bold: true
                font.pixelSize: 20
                Layout.alignment: Qt.AlignHCenter 
            }
            TextArea { 
                id: addContent
                placeholderText: "Nội dung câu hỏi"
                Layout.fillWidth: true
                Layout.preferredHeight: 100
                background: Rectangle { border.color: "#ccc" }
                selectByMouse: true 
            }
            GridLayout {
                columns: 2
                Layout.fillWidth: true
                TextField { id: addA; placeholderText: "Đáp án A"; Layout.fillWidth: true; selectByMouse: true }
                TextField { id: addB; placeholderText: "Đáp án B"; Layout.fillWidth: true; selectByMouse: true }
                TextField { id: addC; placeholderText: "Đáp án C"; Layout.fillWidth: true; selectByMouse: true }
                TextField { id: addD; placeholderText: "Đáp án D"; Layout.fillWidth: true; selectByMouse: true }
            }
            RowLayout {
                Text { text: "Đáp án đúng:" }
                ComboBox { id: addCorrect; model: ["A", "B", "C", "D"] }
            }
            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 20
                Button { text: "Hủy"; onClicked: addQuestionPopup.close() }
                Button { 
                    text: "Thêm"; highlighted: true
                    onClicked: {
                        backEnd.add_question(topicId, addContent.text, addA.text, addB.text, addC.text, addD.text, addCorrect.currentText)
                        backEnd.list_questions(topicId)
                        addQuestionPopup.close()
                    }
                }
            }
        }
    }

    // Popup Sửa câu hỏi
    Popup {
        id: editQuestionPopup
        property string qId: ""
        property string content: ""
        property string optA: ""
        property string optB: ""
        property string optC: ""
        property string optD: ""
        property string correct: ""
        
        width: 600
        height: 500
        anchors.centerIn: parent
        modal: true
        background: Rectangle { radius: 10; border.color: "#ccc" }
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            Text { 
                text: "Sửa câu hỏi"
                font.bold: true
                font.pixelSize: 20
                Layout.alignment: Qt.AlignHCenter 
            }
            TextArea { 
                id: editContent
                text: editQuestionPopup.content
                Layout.fillWidth: true
                Layout.preferredHeight: 100
                background: Rectangle { border.color: "#ccc" }
                selectByMouse: true 
            }
            GridLayout {
                columns: 2
                Layout.fillWidth: true
                TextField { id: editA; text: editQuestionPopup.optA; Layout.fillWidth: true; selectByMouse: true }
                TextField { id: editB; text: editQuestionPopup.optB; Layout.fillWidth: true; selectByMouse: true }
                TextField { id: editC; text: editQuestionPopup.optC; Layout.fillWidth: true; selectByMouse: true }
                TextField { id: editD; text: editQuestionPopup.optD; Layout.fillWidth: true; selectByMouse: true }
            }
            RowLayout {
                Text { text: "Đáp án đúng:" }
                ComboBox { 
                    id: editCorrect
                    model: ["A", "B", "C", "D"]
                    currentIndex: ["A", "B", "C", "D"].indexOf(editQuestionPopup.correct)
                }
            }
            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 20
                Button { text: "Hủy"; onClicked: editQuestionPopup.close() }
                Button { 
                    text: "Lưu"; highlighted: true
                    onClicked: {
                        backEnd.edit_question(editQuestionPopup.qId, editContent.text, editA.text, editB.text, editC.text, editD.text, editCorrect.currentText)
                        backEnd.list_questions(topicId)
                        editQuestionPopup.close()
                    }
                }
            }
        }
    }

    // Popup Xác nhận xóa câu hỏi
    Popup {
        id: confirmDeleteQPopup
        property string qId: ""
        width: 300
        height: 180
        anchors.centerIn: parent
        modal: true
        background: Rectangle { radius: 10; border.color: "red" }
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            Text { text: "Xác nhận xóa câu hỏi này?"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 20
                Button { text: "Hủy"; onClicked: confirmDeleteQPopup.close() }
                Button { 
                    text: "Xóa"; palette.buttonText: "white"
                    background: Rectangle { color: "red"; radius: 5 }
                    onClicked: {
                        backEnd.delete_question(confirmDeleteQPopup.qId)
                        backEnd.list_questions(topicId)
                        confirmDeleteQPopup.close()
                    }
                }
            }
        }
    }
}
