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

    // Model chứa tất cả topic lấy từ C++
    ListModel { id: allTopicsModel }
    
    // Model chứa các topic đang hiển thị (sau khi search)
    ListModel { id: filteredTopicsModel }

    // Model chứa các topic đã chọn (để hiển thị bên trái)
    ListModel { id: selectedTopicsModel }

    // Model chứa các câu hỏi tự soạn (NEW)
    ListModel { id: customQuestionsModel }

    // Hàm cập nhật danh sách hiển thị dựa trên từ khóa tìm kiếm
    function filterTopics(query) {
        filteredTopicsModel.clear()
        var lowerQuery = query.toLowerCase()
        for (var i = 0; i < allTopicsModel.count; i++) {
            var item = allTopicsModel.get(i)
            if (item.name.toLowerCase().indexOf(lowerQuery) !== -1) {
                filteredTopicsModel.append(item)
            }
        }
    }

    // Hàm cập nhật danh sách đã chọn (Bên trái)
    function updateSelectedTopics() {
        selectedTopicsModel.clear()
        for (var i = 0; i < allTopicsModel.count; i++) {
            var item = allTopicsModel.get(i)
            if (item.selectedCount > 0) {
                selectedTopicsModel.append(item)
            }
        }
    }

    Connections {
        target: backEnd
        onTopicListChanged: {
            allTopicsModel.clear()
            var list = backEnd.topic_list
            for (var i = 0; i < list.length; i++) {
                var obj = list[i]
                obj.selectedCount = 0 
                allTopicsModel.append(obj)
            }
            filterTopics(searchInput.text)
            updateSelectedTopics()
        }
    }

    Component.onCompleted: {
        backEnd.list_topics()
    }

    background: Rectangle { color: "#F0F2F5" }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 20

        // ============================================================
        // CỘT TRÁI: CẤU HÌNH & TỔNG QUAN
        // ============================================================
        Rectangle {
            Layout.fillHeight: true
            Layout.preferredWidth: parent.width * 0.35
            color: "white"
            radius: 10
            border.color: "#DDD"
            border.width: 1

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 15

                Text {
                    text: "Cấu hình phòng"
                    font.pixelSize: 20
                    font.bold: true
                    color: "#2E3A59"
                }

                // --- Settings ---
                GroupBox {
                    title: "Thiết lập chung"
                    Layout.fillWidth: true
                    ColumnLayout {
                        width: parent.width
                        spacing: 10

                        RowLayout {
                            Text { text: "Chế độ:"; font.bold: true }
                            ComboBox {
                                id: typeCombo
                                Layout.fillWidth: true
                                model: ["Công khai (Public)", "Riêng tư (Private)"]
                            }
                        }

                        RowLayout {
                            Text { text: "Thời gian:"; font.bold: true }
                            TextField {
                                id: inputTotalTime
                                Layout.fillWidth: true
                                placeholderText: "Phút"
                                inputMethodHints: Qt.ImhDigitsOnly
                                selectByMouse: true
                            }
                        }
                    }
                }

                // --- Summary List ---
                Text {
                    text: "Tổng quan câu hỏi"
                    font.pixelSize: 18
                    font.bold: true
                    color: "#2E3A59"
                    Layout.topMargin: 10
                }

                ListView {
                    id: summaryListView
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    // Dùng visual model hoặc hiển thị kết hợp
                    model: selectedTopicsModel 
                    spacing: 5

                    header: Rectangle {
                        width: summaryListView.width
                        height: 30
                        color: "transparent"
                        visible: customQuestionsModel.count > 0
                        RowLayout {
                            anchors.fill: parent
                            Text { text: "Câu hỏi tự soạn:"; font.bold: true; color: "#E65100" }
                            Text { text: customQuestionsModel.count + " câu"; color: "#E65100" }
                        }
                    }

                    delegate: Rectangle {
                        width: summaryListView.width
                        height: 40
                        color: "#E3F2FD"
                        radius: 5
                        border.color: "#90CAF9"

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 10
                            Text {
                                text: model.name
                                Layout.fillWidth: true
                                elide: Text.ElideRight
                                font.bold: true
                            }
                            Text {
                                text: "x" + model.selectedCount
                                color: "#1E88E5"
                                font.bold: true
                            }
                        }
                    }
                }

                // --- Action Buttons ---
                MenuButton {
                    text: "Tạo phòng"
                    Layout.fillWidth: true
                    onClick: {
                        if (inputTotalTime.text === "") {
                            notifyErrPopup.popMessage = "Vui lòng nhập thời gian"
                            notifyErrPopup.open()
                            return
                        }
                        
                        var totalQuestions = 0
                        var selectionStr = ""
                        
                        // 1. Gom Topic
                        for (var i = 0; i < allTopicsModel.count; i++) {
                            var item = allTopicsModel.get(i)
                            if (item.selectedCount > 0) {
                                if (selectionStr !== "") selectionStr += ","
                                selectionStr += item.id + ":" + item.selectedCount
                                totalQuestions += item.selectedCount
                            }
                        }
                        
                        // 2. Gom Custom Questions
                        var customQStr = ""
                        for (var j = 0; j < customQuestionsModel.count; j++) {
                            var q = customQuestionsModel.get(j)
                            if (customQStr !== "") customQStr += "###"
                            // Format: Content|A|B|C|D|Correct
                            customQStr += q.content + "|" + q.optA + "|" + q.optB + "|" + q.optC + "|" + q.optD + "|" + q.correct
                            totalQuestions++
                        }

                        if (totalQuestions === 0) {
                            notifyErrPopup.popMessage = "Vui lòng chọn hoặc tạo ít nhất 1 câu hỏi"
                            notifyErrPopup.open()
                            return
                        }

                        var isPublicStr = (typeCombo.currentIndex === 0) ? "1" : "0"
                        var totalTime = parseInt(inputTotalTime.text)

                        waitPopup.popMessage = "Đang tạo phòng..."
                        waitPopup.open()
                        
                        // Gửi cả customQStr sang Backend (cần update backend để nhận tham số này)
                        // Hiện tại gửi tạm nối vào 1 chuỗi hoặc cần update hàm C++
                        // Tạm thời gọi hàm cũ, logic backend cần update sau
                        act = "new_room"
                        backEnd.new_room_with_custom(isPublicStr, selectionStr, customQStr, totalTime)
                    }
                }
                
                MenuButton {
                    text: "Quay lại"
                    Layout.fillWidth: true
                    buttonColor: "#757575"
                    onClick: stackView.pop()
                }
            }
        }

        // ============================================================
        // CỘT PHẢI: TAB LAYOUT
        // ============================================================
        Rectangle {
            Layout.fillHeight: true
            Layout.fillWidth: true
            color: "white"
            radius: 10
            border.color: "#DDD"
            border.width: 1
            clip: true

            ColumnLayout {
                anchors.fill: parent
                spacing: 0

                TabBar {
                    id: rightTabBar
                    Layout.fillWidth: true
                    
                    TabButton { text: "Chọn từ chủ đề" }
                    TabButton { text: "Tự soạn câu hỏi" }
                }

                StackLayout {
                    currentIndex: rightTabBar.currentIndex
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    
                    // --- TAB 1: EXISTING TOPICS ---
                    Item {
                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 15
                            spacing: 10

                            // Search
                            TextField {
                                id: searchInput
                                Layout.fillWidth: true
                                placeholderText: "Tìm kiếm chủ đề..."
                                font.pixelSize: 16
                                selectByMouse: true
                                onTextChanged: filterTopics(text)
                            }

                            // List
                            ListView {
                                id: topicListView
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                clip: true
                                model: filteredTopicsModel
                                spacing: 8

                                delegate: Rectangle {
                                    width: topicListView.width
                                    height: 60
                                    color: "white"
                                    border.color: "#EEE"
                                    border.width: 1
                                    radius: 5

                                    RowLayout {
                                        anchors.fill: parent
                                        anchors.margins: 10
                                        spacing: 15

                                        Column {
                                            Layout.fillWidth: true
                                            Text { 
                                                text: model.name; font.bold: true; font.pixelSize: 16; color: "#333"
                                            }
                                            Text { 
                                                text: "Tổng: " + model.questionCount + " câu"; font.pixelSize: 12; color: "#888"
                                            }
                                        }

                                        SpinBox {
                                            from: 0; to: model.questionCount
                                            value: model.selectedCount
                                            editable: true
                                            Layout.preferredWidth: 120
                                            onValueModified: {
                                                for(var i=0; i<allTopicsModel.count; i++) {
                                                    if (allTopicsModel.get(i).id === model.id) {
                                                        allTopicsModel.setProperty(i, "selectedCount", value)
                                                        break
                                                    }
                                                }
                                                updateSelectedTopics()
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    // --- TAB 2: CUSTOM QUESTIONS ---
                    Item {
                        ScrollView {
                            anchors.fill: parent
                            contentWidth: availableWidth
                            
                            ColumnLayout {
                                width: parent.width
                                spacing: 15
                                anchors.margins: 15

                                Text {
                                    text: "Nhập thông tin câu hỏi mới"
                                    font.bold: true
                                    font.pixelSize: 16
                                    color: "#333"
                                    Layout.topMargin: 15
                                    Layout.leftMargin: 15
                                }

                                // Content Input
                                TextArea {
                                    id: newQContent
                                    placeholderText: "Nhập nội dung câu hỏi..."
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 80
                                    Layout.margins: 15
                                    background: Rectangle { border.color: "#ccc"; radius: 5 }
                                }

                                GridLayout {
                                    columns: 2
                                    Layout.fillWidth: true
                                    Layout.margins: 15
                                    columnSpacing: 10
                                    rowSpacing: 10

                                    TextField { id: optA; placeholderText: "Đáp án A"; Layout.fillWidth: true }
                                    TextField { id: optB; placeholderText: "Đáp án B"; Layout.fillWidth: true }
                                    TextField { id: optC; placeholderText: "Đáp án C"; Layout.fillWidth: true }
                                    TextField { id: optD; placeholderText: "Đáp án D"; Layout.fillWidth: true }
                                }

                                RowLayout {
                                    Layout.margins: 15
                                    Text { text: "Đáp án đúng:"; font.pixelSize: 16 }
                                    ComboBox {
                                        id: correctCombo
                                        model: ["A", "B", "C", "D"]
                                        Layout.preferredWidth: 100
                                    }
                                    Item { Layout.fillWidth: true } // Spacer
                                    Button {
                                        text: "Thêm vào danh sách"
                                        highlighted: true
                                        onClicked: {
                                            if (newQContent.text === "" || optA.text === "" || optB.text === "" || optC.text === "" || optD.text === "") {
                                                notifyErrPopup.popMessage = "Vui lòng nhập đủ thông tin"
                                                notifyErrPopup.open()
                                                return
                                            }
                                            
                                            customQuestionsModel.append({
                                                "content": newQContent.text,
                                                "optA": optA.text,
                                                "optB": optB.text,
                                                "optC": optC.text,
                                                "optD": optD.text,
                                                "correct": correctCombo.currentText
                                            })

                                            // Clear inputs
                                            newQContent.text = ""
                                            optA.text = ""
                                            optB.text = ""
                                            optC.text = ""
                                            optD.text = ""
                                            correctCombo.currentIndex = 0
                                        }
                                    }
                                }

                                Rectangle { height: 1; Layout.fillWidth: true; color: "#DDD"; Layout.margins: 15 }

                                Text {
                                    text: "Danh sách tự soạn (" + customQuestionsModel.count + ")"
                                    font.bold: true
                                    Layout.margins: 15
                                }

                                ListView {
                                    id: customListView
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 200
                                    Layout.margins: 15
                                    clip: true
                                    model: customQuestionsModel
                                    spacing: 5
                                    
                                    delegate: Rectangle {
                                        width: customListView.width
                                        height: 50
                                        color: "#FFF3E0"
                                        radius: 5
                                        border.color: "#FFCC80"

                                        RowLayout {
                                            anchors.fill: parent
                                            anchors.margins: 10
                                            Text {
                                                text: (index + 1) + ". " + model.content
                                                Layout.fillWidth: true
                                                elide: Text.ElideRight
                                            }
                                            Text {
                                                text: "[" + model.correct + "]"
                                                font.bold: true
                                                color: "red"
                                            }
                                            Button {
                                                text: "X"
                                                flat: true
                                                Layout.preferredWidth: 30
                                                onClicked: customQuestionsModel.remove(index)
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // Popup Detail (Giữ nguyên)
    Popup {
        id: detailPopup
        width: 600
        height: 400
        anchors.centerIn: parent
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        
        property string topicName: ""
        property string topicId: ""

        background: Rectangle {
            color: "white"
            radius: 10
            border.color: "#ccc"
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 20

            Text {
                text: "Chi tiết chủ đề: " + detailPopup.topicName
                font.bold: true
                font.pixelSize: 20
                Layout.alignment: Qt.AlignHCenter
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#F9F9F9"
                border.color: "#EEE"
                
                Text {
                    anchors.centerIn: parent
                    text: "Topic ID: " + detailPopup.topicId
                    horizontalAlignment: Text.AlignHCenter
                    color: "#888"
                }
            }

            Button {
                text: "Đóng"
                Layout.alignment: Qt.AlignHCenter
                onClicked: detailPopup.close()
            }
        }
    }
}