import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: listTopicsPage
    width: 1280
    height: 960

    property BackEnd backEnd

    background: Rectangle { color: "#F0F2F5" }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 40
        spacing: 20

        RowLayout {
            Layout.fillWidth: true
            Text {
                text: "DANH SÁCH CHỦ ĐỀ CỦA TÔI"
                font.pixelSize: 32
                font.bold: true
                color: "#2E3A59"
            }
            Item { Layout.fillWidth: true }
            MenuButton {
                text: "Tạo Topic mới"
                width: 200
                onClick: {
                    stackView.push("CreateTopicPage.qml", { "backEnd": backEnd })
                }
            }
        }

        // Danh sách các Topic
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "white"
            radius: 10
            border.color: "#DDD"
            clip: true

            ListView {
                id: topicsListView
                anchors.fill: parent
                anchors.margins: 10
                spacing: 10
                model: backEnd.topic_list

                delegate: Item {
                    width: topicsListView.width
                    height: modelData.isOwner ? 80 : 0
                    visible: modelData.isOwner
                    
                    Rectangle {
                        anchors.fill: parent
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
                                    text: modelData.name
                                    font.bold: true
                                    font.pixelSize: 18
                                }
                                Text {
                                    text: "Số câu hỏi: " + modelData.questionCount + " | Chế độ: " + (modelData.isPublic ? "Công khai" : "Riêng tư")
                                    font.pixelSize: 14
                                    color: "#666"
                                }
                            }

                            RowLayout {
                                spacing: 10
                                Button {
                                    text: "Quản lý câu hỏi"
                                    onClicked: {
                                        backEnd.list_questions(modelData.id)
                                        stackView.push("TopicQuestions.qml", { 
                                            "backEnd": backEnd, 
                                            "topicId": modelData.id,
                                            "topicName": modelData.name,
                                            "isTopicOwner": true
                                        })
                                    }
                                }
                                Button {
                                    text: "Sửa"
                                    onClicked: {
                                        editTopicPopup.topicId = modelData.id
                                        editTopicPopup.topicName = modelData.name
                                        editTopicPopup.isPublic = modelData.isPublic === 1
                                        editTopicPopup.open()
                                    }
                                }
                                Button {
                                    text: "Xóa"
                                    palette.buttonText: "red"
                                    onClicked: {
                                        confirmDeletePopup.topicId = modelData.id
                                        confirmDeletePopup.topicName = modelData.name
                                        confirmDeletePopup.open()
                                    }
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

    // Popup Xác nhận xóa
    Popup {
        id: confirmDeletePopup
        property string topicId: ""
        property string topicName: ""
        width: 350
        height: 200
        anchors.centerIn: parent
        modal: true
        background: Rectangle { radius: 10; border.color: "red"; border.width: 1 }
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            Text { text: "Xác nhận xóa?"; font.bold: true; Layout.alignment: Qt.AlignHCenter; font.pixelSize: 18 }
            Text { 
                text: "Bạn có chắc muốn xóa chủ đề '" + confirmDeletePopup.topicName + "'?\nTất cả câu hỏi bên trong sẽ bị xóa!"; 
                wrapMode: Text.WordWrap; Layout.fillWidth: true; horizontalAlignment: Text.AlignHCenter 
            }
            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 20
                Button { text: "Hủy"; onClicked: confirmDeletePopup.close() }
                Button { 
                    text: "Xóa"; 
                    contentItem: Text { text: "Xóa"; color: "white"; horizontalAlignment: Text.AlignHCenter }
                    background: Rectangle { color: "red"; radius: 5 }
                    onClicked: { backEnd.delete_topic(confirmDeletePopup.topicId); confirmDeletePopup.close() } 
                }
            }
        }
    }

    // Popup Tạo Topic mới
    Popup {
        id: createTopicPopup
        width: 400
        height: 300
        anchors.centerIn: parent
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

        background: Rectangle { radius: 10; border.color: "#ccc" }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            Text { text: "Tạo chủ đề mới"; font.bold: true; font.pixelSize: 20; Layout.alignment: Qt.AlignHCenter }
            TextField { id: newTopicName; placeholderText: "Tên chủ đề"; Layout.fillWidth: true; selectByMouse: true }
            CheckBox { id: isPublicCheck; text: "Công khai (Public)" }
            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 20
                Button { text: "Hủy"; onClicked: createTopicPopup.close() }
                Button { 
                    text: "Tạo"; highlighted: true 
                    onClicked: {
                        if (newTopicName.text !== "") {
                            backEnd.create_topic(newTopicName.text, isPublicCheck.checked ? 1 : 0)
                            newTopicName.text = ""
                            createTopicPopup.close()
                        }
                    }
                }
            }
        }
    }
    
    // Popup Sửa Topic
    Popup {
        id: editTopicPopup
        property string topicId: ""
        property string topicName: ""
        property bool isPublic: false
        
        width: 400
        height: 300
        anchors.centerIn: parent
        modal: true
        
        background: Rectangle { radius: 10; border.color: "#ccc" }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            Text { text: "Sửa chủ đề"; font.bold: true; font.pixelSize: 20; Layout.alignment: Qt.AlignHCenter }
            TextField { 
                id: editNameField
                text: editTopicPopup.topicName
                Layout.fillWidth: true 
                selectByMouse: true
            }
            CheckBox { 
                id: editPublicCheck
                text: "Công khai (Public)"
                checked: editTopicPopup.isPublic
            }
            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 20
                Button { text: "Hủy"; onClicked: editTopicPopup.close() }
                Button { 
                    text: "Lưu"; highlighted: true 
                    onClicked: {
                        backEnd.edit_topic(editTopicPopup.topicId, editNameField.text, editPublicCheck.checked ? 1 : 0)
                        editTopicPopup.close()
                    }
                }
            }
        }
    }
}