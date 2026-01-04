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
        
        // Khi tạo phòng luyện tập thành công, tự động vào thi luôn
        function onNewRoomSuccess(val) {
            var parts = val.split('|')
            var roomId = parts[0]
            backEnd.start_test(parseInt(roomId))
            stackView.push("ExamPage.qml", {
                "room_id": roomId,
                "time_remain": parseInt(inputTotalTime.text) * 60,
                "total_time": parseInt(inputTotalTime.text) * 60,
                "backEnd": backEnd
            })
        }
    }

    Component.onCompleted: backEnd.list_topics()

    background: Rectangle { color: "#E8F5E9" } // Màu xanh lá nhẹ cho chế độ luyện tập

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
                        if (totalQuestions === 0) return
                        
                        var now = new Date()
                        var openTime = Qt.formatDateTime(now, "yyyy-MM-dd_HH:mm:ss")
                        var closeTime = Qt.formatDateTime(new Date(now.getTime() + 24*60*60*1000), "yyyy-MM-dd_HH:mm:ss")
                        
                        waitPopup.popMessage = "Đang khởi tạo..."; waitPopup.open()
                        backEnd.new_room("0", selectionStr, parseInt(inputTotalTime.text), openTime, closeTime)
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
