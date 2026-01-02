import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Dialogs 1.2
import Edu_App.BackEnd 1.0

Page{
    id: menuStart
    width: 1280
    height: 960

    property BackEnd backEnd
    background: Rectangle { color: "#E8F3FF" }
    Column {
        id: menuColumn
        spacing: 20
        anchors.centerIn: parent

        MenuButton {
            text: "Bắt đầu"
            onClicked: {
                waitPopup.popMessage = "Đang kết nối đến máy chủ ..."
                waitPopup.open()
                act = "connect2server"
                backEnd.connectToServer()
            }
        }

        MenuButton {
            text: "Thoát"
            onClicked: {
                Qt.quit()
            }
        }
    }
}
