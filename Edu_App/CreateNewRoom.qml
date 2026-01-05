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

    ListModel { id: allTopicsModel }
    ListModel { id: filteredTopicsModel }
    ListModel { id: selectedTopicsModel }
    ListModel { id: tempQuestionModel }

    // Lưu trữ dữ liệu chọn cho từng topic
    property var randomCounts: ({})      // { "topicID": count }
    property var manualSelections: ({})  // { "topicID": [qId1, qId2] }
    property var selectionModes: ({})    // { "topicID": "R" or "M" }

    // Lưu trạng thái lọc hiện tại
    property int currentFilterMode: 0 // 0: All, 1: My Topics

    function filterTopics(query) {
        filteredTopicsModel.clear()
        var lowerQuery = query.toLowerCase()
        for (var i = 0; i < allTopicsModel.count; i++) {
            var item = allTopicsModel.get(i)
            
            // 1. Kiểm tra từ khóa tìm kiếm
            var nameMatch = item.name.toLowerCase().indexOf(lowerQuery) !== -1
            
            // 2. Kiểm tra bộ lọc
            var filterMatch = true
            if (currentFilterMode === 1) { // Chỉ hiện của tôi
                filterMatch = (item.isOwner === 1 || item.isOwner === true)
            }

            if (nameMatch && filterMatch) {
                filteredTopicsModel.append(item)
            }
        }
    }

    function updateSelectedTopics() {
        selectedTopicsModel.clear()
        for (var i = 0; i < allTopicsModel.count; i++) {
            var item = allTopicsModel.get(i)
            var mode = selectionModes[item.id] || ""
            var count = 0
            
            if (mode === "R") {
                count = randomCounts[item.id] || 0
            } else if (mode === "M") {
                var list = manualSelections[item.id] || []
                count = list.length
            }

            if (count > 0) {
                selectedTopicsModel.append({
                    "id": item.id,
                    "name": item.name,
                    "count": count,
                    "mode": mode
                })
            }
        }
    }

    Connections {
        target: backEnd
        function onTopicListChanged() {
            allTopicsModel.clear()
            var list = backEnd.topic_list
            for (var i = 0; i < list.length; i++) {
                allTopicsModel.append(list[i])
            }
            filterTopics(searchInput.text)
            updateSelectedTopics()
        }
        
        function onQuestionListChanged() {
            tempQuestionModel.clear()
            var list = backEnd.question_list
            var currentTopicId = manualSelectPopup.topicId
            var selectedIds = manualSelections[currentTopicId] || []

            for (var i = 0; i < list.length; i++) {
                var q = list[i]
                q.checked = (selectedIds.indexOf(q.id) !== -1)
                tempQuestionModel.append(q)
            }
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
        // CỘT TRÁI: CẤU HÌNH & TỔNG HỢP
        // ============================================================
        Rectangle {
            Layout.fillHeight: true
            Layout.preferredWidth: parent.width * 0.35
            color: "white"; radius: 10; border.color: "#DDD"; border.width: 1

            ColumnLayout {
                anchors.fill: parent; anchors.margins: 20; spacing: 15

                Text { text: "Cấu hình phòng"; font.pixelSize: 20; font.bold: true; color: "#2E3A59" }

                GroupBox {
                    title: "Thiết lập chung"; Layout.fillWidth: true
                    ColumnLayout {
                        width: parent.width; spacing: 10
                        RowLayout {
                            Text { text: "Chế độ:"; font.bold: true }
                            ComboBox { id: typeCombo; Layout.fillWidth: true; model: ["Công khai", "Riêng tư"] }
                        }
                        RowLayout {
                            Text { text: "Thời gian làm bài:"; font.bold: true }
                            TextField { id: inputTotalTime; Layout.fillWidth: true; placeholderText: "Phút"; inputMethodHints: Qt.ImhDigitsOnly; selectByMouse: true }
                        }
                        
                        ColumnLayout {
                            Layout.fillWidth: true; spacing: 5
                            Text { text: "Thời gian bắt đầu:"; font.bold: true }
                            Button {
                                id: btnOpenTime
                                Layout.fillWidth: true
                                text: inputOpenTime.text
                                onClicked: openTimePicker.open()
                            }
                            TextField { id: inputOpenTime; visible: false; text: Qt.formatDateTime(new Date(), "yyyy-MM-dd HH:mm:ss") }
                        }

                        ColumnLayout {
                            Layout.fillWidth: true; spacing: 5
                            Text { text: "Thời gian kết thúc:"; font.bold: true }
                            Button {
                                id: btnCloseTime
                                Layout.fillWidth: true
                                text: inputCloseTime.text
                                onClicked: closeTimePicker.open()
                            }
                            TextField { id: inputCloseTime; visible: false; text: Qt.formatDateTime(new Date(new Date().getTime() + 2*60*60*1000), "yyyy-MM-dd HH:mm:ss") }
                        }
                    }
                }

                Text { text: "Câu hỏi đã chọn"; font.pixelSize: 18; font.bold: true; color: "#2E3A59"; Layout.topMargin: 10 }

                ListView {
                    id: summaryListView
                    Layout.fillWidth: true; Layout.fillHeight: true; clip: true
                    model: selectedTopicsModel; spacing: 5
                    delegate: Rectangle {
                        width: summaryListView.width; height: 40; color: "#E3F2FD"; radius: 5; border.color: "#90CAF9"
                        RowLayout {
                            anchors.fill: parent; anchors.margins: 10
                            Text { 
                                text: model.name; Layout.fillWidth: true; elide: Text.ElideRight; font.bold: true 
                            }
                            
                                Text {
                                    text: "Chi tiết"
                                    visible: model.mode === "M"
                                    font.pixelSize: 11; font.underline: true; color: "#1565C0"
                                    MouseArea {
                                        anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                        onClicked: {
                                            manualSelectPopup.topicId = model.id
                                            manualSelectPopup.topicName = model.name
                                            backEnd.list_questions(model.id) // Load danh sách câu hỏi
                                            manualSelectPopup.open()
                                        }
                                    }
                                }

                            Text { 
                                text: (model.mode === "R" ? "[Ngẫu nhiên] " : "[Tự chọn] ") + model.count + " câu"
                                color: "#1E88E5"; font.bold: true 
                            }
                        }
                    }
                    Text { anchors.centerIn: parent; text: "Chưa chọn câu hỏi nào"; visible: selectedTopicsModel.count === 0; color: "#999"; font.italic: true }
                }

                MenuButton {
                    text: "Tạo phòng"; Layout.fillWidth: true
                    onClick: {
                        if (inputTotalTime.text === "") { notifyErrPopup.popMessage = "Vui lòng nhập thời gian"; notifyErrPopup.open(); return }
                        var totalQuestions = 0; var selectionStr = ""
                        for (var i = 0; i < allTopicsModel.count; i++) {
                            var item = allTopicsModel.get(i); var mode = selectionModes[item.id] || ""
                            if (mode === "R") {
                                var count = randomCounts[item.id] || 0
                                if (count > 0) {
                                    if (selectionStr !== "") selectionStr += ","
                                    selectionStr += item.id + ":R:" + count; totalQuestions += count
                                }
                            } else if (mode === "M") {
                                var list = manualSelections[item.id] || []
                                if (list.length > 0) {
                                    if (selectionStr !== "") selectionStr += ","
                                    selectionStr += item.id + ":M:" + list.join("-"); totalQuestions += list.length
                                }
                            }
                        }
                        if (totalQuestions === 0) { notifyErrPopup.popMessage = "Vui lòng chọn ít nhất 1 câu hỏi"; notifyErrPopup.open(); return }
                        var isPublicStr = (typeCombo.currentIndex === 0) ? "1" : "0"
                        
                        var openTimeStr = inputOpenTime.text.replace(" ", "_")
                        var closeTimeStr = inputCloseTime.text.replace(" ", "_")

                        waitPopup.popMessage = "Đang tạo phòng..."; waitPopup.open()
                        backEnd.new_room(isPublicStr, selectionStr, parseInt(inputTotalTime.text), openTimeStr, closeTimeStr, 0)
                    }
                }
                MenuButton { text: "Quay lại"; Layout.fillWidth: true; buttonColor: "#757575"; onClick: stackView.pop() }
            }
        }

        // ============================================================
        // CỘT PHẢI: DANH SÁCH TOPIC
        // ============================================================
        Rectangle {
            Layout.fillHeight: true; Layout.fillWidth: true; color: "white"; radius: 10; border.color: "#DDD"; border.width: 1

            ColumnLayout {
                anchors.fill: parent; anchors.margins: 20; spacing: 15
                RowLayout {
                    Layout.fillWidth: true; spacing: 10
                    
                    ComboBox {
                        model: ["Tất cả", "Chủ đề của tôi"]
                        Layout.preferredWidth: 150
                        onCurrentIndexChanged: {
                            currentFilterMode = currentIndex
                            filterTopics(searchInput.text)
                        }
                    }

                    TextField { id: searchInput; Layout.fillWidth: true; placeholderText: "Tìm kiếm chủ đề..."; font.pixelSize: 16; onTextChanged: filterTopics(text) }
                    Button { text: "+ Tạo Topic Mới"; highlighted: true; onClicked: stackView.push("CreateTopicPage.qml", { "backEnd": backEnd }) }
                }

                ListView {
                    id: topicListView
                    Layout.fillWidth: true; Layout.fillHeight: true; clip: true; model: filteredTopicsModel; spacing: 10
                    delegate: Rectangle {
                        width: topicListView.width; height: 70; color: "white"; border.color: "#EEE"; radius: 5
                        RowLayout {
                            anchors.fill: parent; anchors.margins: 10; spacing: 15
                            Column {
                                Layout.fillWidth: true
                                Text { text: model.name; font.bold: true; font.pixelSize: 16; color: "#333" }
                                RowLayout {
                                    spacing: 8
                                    Text { text: "Có " + model.questionCount + " câu"; font.pixelSize: 12; color: "#888" }
                                    Text {
                                        text: model.isOwner ? "[Của bạn]" : "[" + model.ownerName + "]"
                                        font.pixelSize: 12; font.bold: true
                                        color: (model.ownerName === "admin") ? "gray" : (!model.isOwner ? "blue" : (model.isPublic ? "green" : "red"))
                                    }
                                    Text {
                                        text: "Xem câu hỏi"; font.pixelSize: 12; font.bold: true; color: "#3A86FF"
                                        MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                            onClicked: { backEnd.list_questions(model.id); stackView.push("TopicQuestions.qml", { "backEnd": backEnd, "topicId": model.id, "topicName": model.name, "isTopicOwner": (model.isOwner === 1) }) }
                                        }
                                    }
                                }
                            }

                            // 2 NÚT CHỌN
                            RowLayout {
                                spacing: 10
                                Button {
                                    text: "Ngẫu nhiên"
                                    palette.buttonText: (selectionModes[model.id] === "R") ? "white" : "black"
                                    background: Rectangle { color: (selectionModes[model.id] === "R") ? "#2E7D32" : "#E0E0E0"; radius: 5 }
                                    onClicked: {
                                        randomPopup.topicId = model.id
                                        randomPopup.topicName = model.name
                                        randomPopup.maxCount = model.questionCount
                                        randomPopup.currentValue = randomCounts[model.id] || 0
                                        randomPopup.open()
                                    }
                                }
                                Button {
                                    text: "Tự chọn"
                                    palette.buttonText: (selectionModes[model.id] === "M") ? "white" : "black"
                                    background: Rectangle { color: (selectionModes[model.id] === "M") ? "#1565C0" : "#E0E0E0"; radius: 5 }
                                    onClicked: {
                                        manualSelectPopup.topicId = model.id
                                        manualSelectPopup.topicName = model.name
                                        backEnd.list_questions(model.id)
                                        manualSelectPopup.open()
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // POPUP NGẪU NHIÊN
    Popup {
        id: randomPopup
        property string topicId: ""
        property string topicName: ""
        property int maxCount: 0
        property int currentValue: 0
        width: 300; height: 200; anchors.centerIn: parent; modal: true; focus: true
        background: Rectangle { radius: 10; border.color: "#2E7D32" }
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 20; spacing: 15
            Text { text: "Số lượng ngẫu nhiên"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
            SpinBox { id: spinRand; from: 0; to: randomPopup.maxCount; value: randomPopup.currentValue; editable: true; Layout.fillWidth: true }
            RowLayout {
                Layout.fillWidth: true; spacing: 10
                Button { text: "Hủy"; Layout.fillWidth: true; onClicked: randomPopup.close() }
                Button { 
                    text: "Xác nhận"; highlighted: true; Layout.fillWidth: true
                    onClicked: {
                        var tId = randomPopup.topicId
                        selectionModes[tId] = "R"
                        randomCounts[tId] = spinRand.value
                        manualSelections[tId] = []
                        updateSelectedTopics()
                        randomPopup.close()
                    }
                }
            }
        }
    }

    // POPUP TỰ CHỌN
    Popup {
        id: manualSelectPopup
        property string topicId: ""
        property string topicName: ""
        width: 800; height: 600; anchors.centerIn: parent; modal: true; focus: true
        background: Rectangle { radius: 10; border.color: "#1565C0" }
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 20; spacing: 10
            Text { text: "Chọn câu hỏi: " + manualSelectPopup.topicName; font.bold: true; font.pixelSize: 18; Layout.alignment: Qt.AlignHCenter }
            ListView {
                id: popupListView; Layout.fillWidth: true; Layout.fillHeight: true; clip: true; model: tempQuestionModel; spacing: 5
                delegate: Rectangle {
                    width: popupListView.width; height: 50; color: model.checked ? "#E3F2FD" : "#FFF"; border.color: "#EEE"; radius: 5
                    RowLayout {
                        anchors.fill: parent; anchors.margins: 10
                        CheckBox {
                            checked: model.checked
                            onCheckedChanged: {
                                model.checked = checked
                                var tId = manualSelectPopup.topicId
                                var list = manualSelections[tId] || []
                                if (checked) { if (list.indexOf(model.id) === -1) list.push(model.id) }
                                else { var idx = list.indexOf(model.id); if (idx !== -1) list.splice(idx, 1) }
                                manualSelections[tId] = list
                            }
                        }
                        Text { text: model.content; elide: Text.ElideRight; Layout.fillWidth: true }
                    }
                }
            }
            Button {
                text: "Hoàn tất"; Layout.alignment: Qt.AlignHCenter; highlighted: true
                onClicked: {
                    var tId = manualSelectPopup.topicId
                    if ((manualSelections[tId] || []).length > 0) {
                        selectionModes[tId] = "M"
                        randomCounts[tId] = 0
                    } else {
                        selectionModes[tId] = ""
                    }
                    updateSelectedTopics()
                    manualSelectPopup.close()
                }
            }
        }
    }

    // COMPONENT CHỌN THỜI GIAN CHUẨN (TEMPLATE)
    Popup {
        id: openTimePicker
        width: 450; height: 480; anchors.centerIn: parent; modal: true; focus: true
        background: Rectangle { radius: 15; border.color: "#3A86FF"; border.width: 2; color: "#FFFFFF" }
        
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 25; spacing: 20
            Text { text: "Chọn thời gian bắt đầu"; font.bold: true; font.pixelSize: 22; Layout.alignment: Qt.AlignHCenter; color: "#3A86FF" }
            
            GridLayout {
                columns: 3; rowSpacing: 15; columnSpacing: 15; Layout.alignment: Qt.AlignHCenter
                
                Text { text: "Ngày"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
                Text { text: "Tháng"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
                Text { text: "Năm"; font.bold: true; Layout.alignment: Qt.AlignHCenter }

                ComboBox { id: openD; Layout.preferredWidth: 80; model: Array.from({length: 31}, (_, i) => i + 1); currentIndex: new Date().getDate() - 1 }
                ComboBox { id: openM; Layout.preferredWidth: 80; model: Array.from({length: 12}, (_, i) => i + 1); currentIndex: new Date().getMonth() }
                ComboBox { 
                    id: openY
                    Layout.preferredWidth: 100
                    model: [2025, 2026, 2027, 2028, 2029, 2030]
                    Component.onCompleted: {
                        var currentYear = new Date().getFullYear()
                        var idx = model.indexOf(currentYear)
                        if (idx !== -1) currentIndex = idx
                    }
                }

                Text { text: "Giờ"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
                Text { text: "Phút"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
                Text { text: ""; }

                ComboBox { id: openH; Layout.preferredWidth: 80; model: Array.from({length: 24}, (_, i) => i < 10 ? "0"+i : i); currentIndex: new Date().getHours() }
                ComboBox { id: openMin; Layout.preferredWidth: 80; model: Array.from({length: 60}, (_, i) => i < 10 ? "0"+i : i); currentIndex: new Date().getMinutes() }
                Item { Layout.preferredWidth: 100 }
            }

            RowLayout {
                Layout.fillWidth: true; spacing: 15; Layout.topMargin: 20
                Button { text: "Hủy"; Layout.fillWidth: true; onClicked: openTimePicker.close() }
                Button { 
                    text: "Xác nhận"; highlighted: true; Layout.fillWidth: true
                    onClicked: {
                        var dVal = openD.currentText < 10 ? "0" + openD.currentText : openD.currentText
                        var mVal = openM.currentIndex + 1 < 10 ? "0" + (openM.currentIndex + 1) : (openM.currentIndex + 1)
                        var dateStr = openY.currentText + "-" + mVal + "-" + dVal + " " + openH.currentText + ":" + openMin.currentText + ":00"
                        inputOpenTime.text = dateStr
                        openTimePicker.close()
                    }
                }
            }
        }
        onOpened: {
            var now = new Date()
            var currentYear = now.getFullYear()
            openY.currentIndex = openY.model.indexOf(currentYear) !== -1 ? openY.model.indexOf(currentYear) : 0
            openM.currentIndex = now.getMonth()
            openD.currentIndex = now.getDate() - 1
            openH.currentIndex = now.getHours()
            openMin.currentIndex = now.getMinutes()
        }
    }

    Popup {
        id: closeTimePicker
        width: 450; height: 480; anchors.centerIn: parent; modal: true; focus: true
        background: Rectangle { radius: 15; border.color: "#E53935"; border.width: 2; color: "#FFFFFF" }
        
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 25; spacing: 20
            Text { text: "Chọn thời gian kết thúc"; font.bold: true; font.pixelSize: 22; Layout.alignment: Qt.AlignHCenter; color: "#E53935" }
            
            GridLayout {
                columns: 3; rowSpacing: 15; columnSpacing: 15; Layout.alignment: Qt.AlignHCenter
                
                Text { text: "Ngày"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
                Text { text: "Tháng"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
                Text { text: "Năm"; font.bold: true; Layout.alignment: Qt.AlignHCenter }

                ComboBox { id: closeD; Layout.preferredWidth: 80; model: Array.from({length: 31}, (_, i) => i + 1); currentIndex: new Date().getDate() - 1 }
                ComboBox { id: closeM; Layout.preferredWidth: 80; model: Array.from({length: 12}, (_, i) => i + 1); currentIndex: new Date().getMonth() }
                ComboBox { 
                    id: closeY
                    Layout.preferredWidth: 100
                    model: [2025, 2026, 2027, 2028, 2029, 2030]
                    Component.onCompleted: {
                        var currentYear = new Date().getFullYear()
                        var idx = model.indexOf(currentYear)
                        if (idx !== -1) currentIndex = idx
                    }
                }

                Text { text: "Giờ"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
                Text { text: "Phút"; font.bold: true; Layout.alignment: Qt.AlignHCenter }
                Text { text: ""; }

                ComboBox { id: closeH; Layout.preferredWidth: 80; model: Array.from({length: 24}, (_, i) => i < 10 ? "0"+i : i); currentIndex: (new Date().getHours() + 2) % 24 }
                ComboBox { id: closeMin; Layout.preferredWidth: 80; model: Array.from({length: 60}, (_, i) => i < 10 ? "0"+i : i); currentIndex: new Date().getMinutes() }
                Item { Layout.preferredWidth: 100 }
            }

            RowLayout {
                Layout.fillWidth: true; spacing: 15; Layout.topMargin: 20
                Button { text: "Hủy"; Layout.fillWidth: true; onClicked: closeTimePicker.close() }
                Button { 
                    text: "Xác nhận"; highlighted: true; Layout.fillWidth: true
                    onClicked: {
                        var dVal = closeD.currentText < 10 ? "0" + closeD.currentText : closeD.currentText
                        var mVal = closeM.currentIndex + 1 < 10 ? "0" + (closeM.currentIndex + 1) : (closeM.currentIndex + 1)
                        var dateStr = closeY.currentText + "-" + mVal + "-" + dVal + " " + closeH.currentText + ":" + closeMin.currentText + ":00"
                        inputCloseTime.text = dateStr
                        closeTimePicker.close()
                    }
                }
            }
        }
        onOpened: {
            var now = new Date()
            now.setHours(now.getHours() + 2) // Default +2h
            var currentYear = now.getFullYear()
            closeY.currentIndex = closeY.model.indexOf(currentYear) !== -1 ? closeY.model.indexOf(currentYear) : 0
            closeM.currentIndex = now.getMonth()
            closeD.currentIndex = now.getDate() - 1
            closeH.currentIndex = now.getHours()
            closeMin.currentIndex = now.getMinutes()
        }
    }
}