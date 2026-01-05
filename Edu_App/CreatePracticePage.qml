import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: createPracticePage
    width: 1280
    height: 960

    property BackEnd backEnd

    ListModel { id: allTopicsModel }
    ListModel { id: filteredTopicsModel }
    ListModel { id: selectedTopicsModel }
    ListModel { id: tempQuestionModel }

    property var randomCounts: ({})
    property var manualSelections: ({})
    property var selectionModes: ({})
    property int currentFilterMode: 0

    function filterTopics(query) {
        filteredTopicsModel.clear()
        var lowerQuery = query.toLowerCase()
        for (var i = 0; i < allTopicsModel.count; i++) {
            var item = allTopicsModel.get(i)
            var nameMatch = item.name.toLowerCase().indexOf(lowerQuery) !== -1
            var filterMatch = (currentFilterMode === 0) || (item.isOwner === 1)
            if (nameMatch && filterMatch) filteredTopicsModel.append(item)
        }
    }

    function updateSelectedTopics() {
        selectedTopicsModel.clear()
        for (var i = 0; i < allTopicsModel.count; i++) {
            var item = allTopicsModel.get(i)
            var mode = selectionModes[item.id] || ""
            var count = (mode === "R") ? (randomCounts[item.id] || 0) : ((manualSelections[item.id] || []).length)
            if (count > 0) selectedTopicsModel.append({"id": item.id, "name": item.name, "count": count, "mode": mode})
        }
    }

    property bool isCreatingPractice: false
    
    // Properties lưu trạng thái phòng hiện tại để Resume - Bind trực tiếp có kiểm tra null
    property var roomDetail: backEnd.room_detail
    property int currentRoomId: (roomDetail && roomDetail.id) ? parseInt(roomDetail.id) : 0
    property int currentIsStoped: (roomDetail && roomDetail.isStoped) ? parseInt(roomDetail.isStoped) : 0
    property int currentTimeRemain: (roomDetail && roomDetail.time_remain) ? parseInt(roomDetail.time_remain) : 0
    property int currentTotalTime: (roomDetail && roomDetail.total_time) ? parseInt(roomDetail.total_time) : 0
    property int currentTotalQuestions: (roomDetail && (roomDetail.number_of_questions || roomDetail.questions)) ? (roomDetail.number_of_questions ? parseInt(roomDetail.number_of_questions) : parseInt(roomDetail.questions)) : 0
    
    Popup {
        id: waitPopup
        property string popMessage: ""
        width: 250; height: 120; modal: true; anchors.centerIn: parent
        background: Rectangle { color: "white"; radius: 10; border.color: "#CCC"; border.width: 1 }
        ColumnLayout {
            anchors.centerIn: parent
            spacing: 10
            BusyIndicator { Layout.alignment: Qt.AlignHCenter }
            Text { text: waitPopup.popMessage; font.pixelSize: 16; Layout.alignment: Qt.AlignHCenter }
        }
    }

    Timer {
        id: startTimer
        interval: 200 // Delay 200ms để đảm bảo Room tạo xong và Socket rảnh
        repeat: false
        property int roomId
        property int totalQ
        onTriggered: {
            console.log("Timer triggered. Starting test for Room ID: " + roomId)
            backEnd.start_test(roomId)
            waitPopup.close()
            stackView.push("ExamPage.qml", {
                "stackView": stackView,
                "room_id": roomId,
                "time_remain": parseInt(inputTotalTime.text) * 60,
                "total_time": parseInt(inputTotalTime.text) * 60,
                "number_of_questions": totalQ,
                "backEnd": backEnd
            })
        }
    }


    Connections {
        target: backEnd
        function onTopicListChanged() {
            allTopicsModel.clear()
            var list = backEnd.topic_list
            for (var i = 0; i < list.length; i++) allTopicsModel.append(list[i])
            filterTopics(searchInput.text)
            updateSelectedTopics()
        }
        function onQuestionListChanged() {
            tempQuestionModel.clear()
            var list = backEnd.question_list
            var selectedIds = manualSelections[manualSelectPopup.topicId] || []
            for (var i = 0; i < list.length; i++) {
                var q = list[i]
                q.checked = (selectedIds.indexOf(q.id) !== -1)
                tempQuestionModel.append(q)
            }
        }
        
        // Xử lý khi thông tin phòng được cập nhật
        function onRoomDetailChanged() {
            // Đã bind trực tiếp qua property binding, không cần cập nhật thủ công
        }
    }

    Component.onCompleted: backEnd.list_topics()

    background: Rectangle { color: "#E8F5E9" }

    RowLayout {
        anchors.fill: parent; anchors.margins: 20; spacing: 20

        Rectangle {
            Layout.fillHeight: true; Layout.preferredWidth: parent.width * 0.35
            color: "white"; radius: 10; border.color: "#A5D6A7"; border.width: 1

            ColumnLayout {
                anchors.fill: parent; anchors.margins: 20; spacing: 15
                Text { text: "Cấu hình Luyện tập"; font.pixelSize: 22; font.bold: true; color: "#2E7D32" }

                GroupBox {
                    title: "Thiết lập"; Layout.fillWidth: true
                    ColumnLayout {
                        width: parent.width; spacing: 10
                        RowLayout {
                            Text { text: "Thời gian làm bài:"; font.bold: true }
                            TextField { id: inputTotalTime; Layout.fillWidth: true; text: "30"; placeholderText: "Phút"; inputMethodHints: Qt.ImhDigitsOnly; selectByMouse: true }
                        }
                        Text { text: "Chế độ: Luyện tập cá nhân (Riêng tư)"; font.italic: true; color: "#666" }
                    }
                }

                Text { text: "Câu hỏi đã chọn"; font.pixelSize: 18; font.bold: true; color: "#2E3A59"; Layout.topMargin: 10 }
                ListView {
                    id: summaryListView; Layout.fillWidth: true; Layout.fillHeight: true; clip: true
                    model: selectedTopicsModel; spacing: 5
                    delegate: Rectangle {
                        width: summaryListView.width; height: 40; color: "#E8F5E9"; radius: 5; border.color: "#C8E6C9"
                        RowLayout {
                            anchors.fill: parent; anchors.margins: 10
                            Text { text: model.name; Layout.fillWidth: true; elide: Text.ElideRight; font.bold: true }
                            Text { text: (model.mode === "R" ? "[Ngẫu nhiên] " : "[Tự chọn] ") + model.count + " câu"; color: "#2E7D32"; font.bold: true }
                        }
                    }
                }

                MenuButton {
                    Layout.fillWidth: true
                    text: "Tiếp tục luyện tập"
                    visible: currentIsStoped === 1 && currentRoomId > 0
                    onClick: {
                        console.log("Resuming test for Room ID: " + currentRoomId)
                        backEnd.resume_test(currentRoomId)
                        stackView.push("ExamPage.qml", {
                            "stackView": stackView,
                            "room_id": currentRoomId,
                            "time_remain": currentTimeRemain,
                            "total_time": currentTotalTime,
                            "number_of_questions": currentTotalQuestions > 0 ? currentTotalQuestions : 10, // Fallback nếu chưa có
                            "backEnd": backEnd
                        })
                    }
                }

                MenuButton {
                    text: "Bắt đầu Luyện tập ngay"; Layout.fillWidth: true; buttonColor: "#4CAF50"
                    onClick: {
                        if (inputTotalTime.text === "") return
                        var totalQuestions = 0; var selectionStr = ""
                        for (var i = 0; i < allTopicsModel.count; i++) {
                            var item = allTopicsModel.get(i); var mode = selectionModes[item.id] || ""
                            if (mode === "R") {
                                var count = randomCounts[item.id] || 0
                                if (count > 0) { selectionStr += (selectionStr===""?"":",") + item.id + ":R:" + count; totalQuestions += count }
                            } else if (mode === "M") {
                                var list = manualSelections[item.id] || []
                                if (list.length > 0) { selectionStr += (selectionStr===""?"":",") + item.id + ":M:" + list.join("-"); totalQuestions += list.length }
                            }
                        }
                        if (totalQuestions === 0) {
                            console.log("Error: No questions selected")
                            waitPopup.popMessage = "Vui lòng chọn câu hỏi!"
                            waitPopup.open()
                            return
                        }
                        
                        // Sử dụng dấu gạch dưới thay vì khoảng trắng để khớp với format server
                        var now = new Date()
                        var openTime = Qt.formatDateTime(now, "yyyy-MM-dd_HH:mm:ss").replace(" ", "_")
                        var closeTime = Qt.formatDateTime(new Date(now.getTime() + 24*60*60*1000), "yyyy-MM-dd_HH:mm:ss").replace(" ", "_")
                        
                        waitPopup.popMessage = "Đang khởi tạo..."; waitPopup.open()
                        
                        // Gọi new_room (blocking call) với type = 1 (Practice)
                        backEnd.new_room("0", selectionStr, parseInt(inputTotalTime.text), openTime, closeTime, 1)
                        
                        var newRoomInfo = backEnd.room_detail
                        if (newRoomInfo && newRoomInfo.id) {
                            var newRoomId = parseInt(newRoomInfo.id)
                            console.log("Room Created ID: " + newRoomId + " Questions: " + totalQuestions)
                            
                            // Sử dụng Timer để gọi start_test sau một khoảng trễ nhỏ
                            startTimer.roomId = newRoomId
                            startTimer.totalQ = totalQuestions
                            startTimer.start()
                        } else {
                            console.log("Error: Room ID not found after creation")
                            waitPopup.popMessage = "Lỗi tạo phòng!"
                            // Giữ popup mở để user thấy lỗi
                        }
                    }
                }
                MenuButton { text: "Quay lại"; Layout.fillWidth: true; buttonColor: "#757575"; onClick: stackView.pop() }
            }
        }

        Rectangle {
            Layout.fillHeight: true; Layout.fillWidth: true; color: "white"; radius: 10; border.color: "#A5D6A7"; border.width: 1
            ColumnLayout {
                anchors.fill: parent; anchors.margins: 20; spacing: 15
                RowLayout {
                    ComboBox { model: ["Tất cả", "Của tôi"]; onCurrentIndexChanged: { currentFilterMode = currentIndex; filterTopics(searchInput.text) } }
                    TextField { id: searchInput; Layout.fillWidth: true; placeholderText: "Tìm chủ đề luyện tập..."; onTextChanged: filterTopics(text) }
                }
                ListView {
                    id: topicListView; Layout.fillWidth: true; Layout.fillHeight: true; clip: true; model: filteredTopicsModel; spacing: 10
                    delegate: Rectangle {
                        width: topicListView.width; height: 60; color: "white"; border.color: "#EEE"; radius: 5
                        RowLayout {
                            anchors.fill: parent; anchors.margins: 10; spacing: 15
                            Column { Layout.fillWidth: true; Text { text: model.name; font.bold: true; font.pixelSize: 16 } Text { text: model.questionCount + " câu"; font.pixelSize: 12; color: "#888" } }
                            RowLayout {
                                Button { text: "Ngẫu nhiên"; onClicked: { randomPopup.topicId = model.id; randomPopup.topicName = model.name; randomPopup.maxCount = model.questionCount; randomPopup.open() } }
                                Button { text: "Tự chọn"; onClicked: { manualSelectPopup.topicId = model.id; manualSelectPopup.topicName = model.name; backEnd.list_questions(model.id); manualSelectPopup.open() } }
                            }
                        }
                    }
                }
            }
        }
    }

    Popup {
        id: randomPopup; property string topicId; property string topicName; property int maxCount
        width: 300; height: 200; anchors.centerIn: parent; modal: true
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 20; spacing: 15
            Text { text: "Số lượng ngẫu nhiên"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
            SpinBox { id: spinRand; from: 0; to: randomPopup.maxCount; editable: true; Layout.fillWidth: true }
            Button { text: "Xác nhận"; Layout.fillWidth: true; onClicked: { selectionModes[randomPopup.topicId]="R"; randomCounts[randomPopup.topicId]=spinRand.value; manualSelections[randomPopup.topicId]=[]; updateSelectedTopics(); randomPopup.close() } }
        }
    }

    Popup {
        id: manualSelectPopup; property string topicId; property string topicName
        width: 600; height: 500; anchors.centerIn: parent; modal: true
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 20; spacing: 10
            Text { text: "Chọn câu hỏi"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
            ListView {
                id: popupListView; Layout.fillWidth: true; Layout.fillHeight: true; clip: true; model: tempQuestionModel
                delegate: CheckBox { text: model.content; checked: model.checked; onCheckedChanged: {
                    var list = manualSelections[manualSelectPopup.topicId] || [];
                    if (checked) { if (list.indexOf(model.id)===-1) list.push(model.id) }
                    else { var idx = list.indexOf(model.id); if (idx!==-1) list.splice(idx,1) }
                    manualSelections[manualSelectPopup.topicId] = list
                } }
            }
            Button { text: "Hoàn tất"; Layout.alignment: Qt.AlignHCenter; onClicked: { 
                var tId = manualSelectPopup.topicId;
                if ((manualSelections[tId] || []).length > 0) { selectionModes[tId] = "M"; randomCounts[tId] = 0 }
                else { selectionModes[tId] = "" }
                updateSelectedTopics(); manualSelectPopup.close() 
            } }
        }
    }
}
