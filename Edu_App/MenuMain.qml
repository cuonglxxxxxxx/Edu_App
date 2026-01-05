import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12

Page {
    id: menuMain
    width: 1280
    height: 960

    property bool showMenuMain: true
    property int sTatus: 0
    property bool clickShowPrizeBtn: false
    property int time: 15
    property int angle: 0

    Connections {
        target: backEnd
        function onJoinRoomSuccess(roomId) {
            stackView.push("RoomDetailPage.qml", { 
                "backEnd": backEnd, 
                "room_id": roomId 
            })
        }
        function onJoinRoomFailed(message) {
            // Hiển thị thông báo lỗi (có thể dùng MessageDialog hoặc Popup đơn giản)
            console.log("Join Room Failed: " + message)
            // notifyErrPopup.popMessage = message; notifyErrPopup.open() // Nếu có popup lỗi chung
        }
    }

    background: Rectangle { color: "#E8F3FF" }

    Column {
        id: mainColumn
        spacing: 20
        anchors.centerIn: parent
        visible: showMenuMain

        Text {
            text: "Xin chào, " + backEnd.user_name
            font.pixelSize: 26
            font.bold: true
            color: "black"
            horizontalAlignment: Text.AlignHCenter
            anchors.horizontalCenter: parent.horizontalCenter
        }

        MenuButton {
            id: newRoomButton
            text: "Tạo phòng mới"
            width: 400

            onClicked: btn1Click()
        }

        MenuButton {
            id: joinRoomButton
            text: "Vào phòng"
            width: 400
            onClicked: joinRoomPopup.open()
        }

        MenuButton {
            id: lisRoomButton
            text: "Danh sách phòng"
            width: 400

            onClicked: btn2Click()
        }

        MenuButton {
            id: myTopicsButton
            text: "Chủ đề của tôi"
            width: 400

            onClicked: btn3Click()
        }

        MenuButton {
            id: practiceButton
            text: "Luyện tập"
            width: 400

            onClicked: btnPracticeClick()
        }

        MenuButton {
            id: myHistoryButton
            text: "📊 Lịch sử thi"
            width: 400

            onClicked: btnHistoryClick()
        }

        MenuButton {
            id: logOutButton
            text: "Đăng xuất"
            width: 400

            onClicked: btn4Click()
        }
    }


    function btn1Click() {
        stackView.push("CreateNewRoom.qml", { "backEnd": backEnd })
    }

    function btn2Click(){
        backEnd.list_room()
        stackView.push("ListRoom.qml",{"backEnd": backEnd})
    }

    function btn3Click() {
        backEnd.list_topics()
        stackView.push("ListTopics.qml", { "backEnd": backEnd })
    }

    function btnPracticeClick() {
        // Có thể cần load danh sách topic trước nếu trang luyện tập cần chọn topic
        backEnd.list_topics() 
        stackView.push("CreatePracticePage.qml", { "backEnd": backEnd })
    }

    function btnHistoryClick() {
        stackView.push("UserHistoryPage.qml", { 
            "stackView": stackView,
            "backEnd": backEnd 
        })
    }

    function btn4Click() {
        backEnd.logOut()
        stackView.pop()
    }

    function resetToDefaultProperties() {
        menuMain.showMenuMain = true
        menuMain.sTatus = 1
    }

    // Popup Join Room
    Popup {
        id: joinRoomPopup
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
            spacing: 20

            Text { text: "Nhập mã phòng"; font.bold: true; font.pixelSize: 20; Layout.alignment: Qt.AlignHCenter }
            
            TextField { 
                id: roomCodeInput
                placeholderText: "Ví dụ: A1B2C3D4"
                Layout.fillWidth: true
                font.pixelSize: 18
                horizontalAlignment: TextInput.AlignHCenter
                inputMethodHints: Qt.ImhUppercaseOnly
                selectByMouse: true
            }

            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 20
                Button { text: "Hủy"; onClicked: joinRoomPopup.close() }
                Button { 
                    text: "Vào phòng"; highlighted: true
                    onClicked: {
                        if (roomCodeInput.text !== "") {
                            // Gọi hàm join_room (cần bổ sung vào Backend nếu chưa có)
                            // Hiện tại dùng hàm join_room trong C client, nhưng cần expose qua C++
                            // Hoặc dùng hàm room_details? Không, join_room là để tham gia (check permission)
                            
                            // Tạm thời gọi hàm mới joinRoomByCode (cần thêm vào backend)
                            backEnd.joinRoomByCode(roomCodeInput.text)
                            joinRoomPopup.close()
                        }
                    }
                }
            }
        }
    }
}
