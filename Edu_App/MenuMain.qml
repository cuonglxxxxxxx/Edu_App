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

    background: Rectangle { color: "#E8F3FF" }

    Column {
        id: mainColumn
        spacing: 20
        anchors.centerIn: parent
        visible: showMenuMain

        Text {
            text: "Welcome, " + backEnd.user_name
            font.pixelSize: 26
            font.bold: true
            color: "black"
            horizontalAlignment: Text.AlignHCenter
            anchors.horizontalCenter: parent.horizontalCenter
        }

        MenuButton {
            id: newRoomButton
            text: "New Room"
            width: 400

            onClicked: btn1Click()
        }

        MenuButton {
            id: lisRoomButton
            text: "List Room"
            width: 400

            onClicked: btn2Click()
        }
        MenuButton {
            id: joinRoomButton
            text: "Join Room by Code"
            width: 400
            onClicked: btnJoinClick()
        }

        MenuButton {
            id: myTopicsButton
            text: "My Topics"
            width: 400

            onClicked: btn3Click()
        }

        MenuButton {
            id: logOutButton
            text: "Log Out"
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
    function btnJoinClick() {
        // Kiểm tra xem file JoinRoomPage.qml có tồn tại chưa
        console.log("Chuyen sang trang Join Room");
        stackView.push("Joinroompage.qml", { "backEnd": backEnd })
    }

    function btn3Click() {
        backEnd.list_topics()
        stackView.push("ListTopics.qml", { "backEnd": backEnd })
    }

    function btn4Click() {
        backEnd.logOut()
        stackView.pop()
    }

    function resetToDefaultProperties() {
        menuMain.showMenuMain = true
        menuMain.sTatus = 1
    }
}
