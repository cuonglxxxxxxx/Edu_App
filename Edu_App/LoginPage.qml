import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Dialogs 1.2
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: loginPage
    width: 1280
    height: 960

    property BackEnd backEnd
    property bool isShowPassword: false

    background: Rectangle { color: "#E8F3FF" }

    Column {
        id: loginColumn
        spacing: 20
        anchors.centerIn: parent

        // Title
        Text {
            text: "Đăng nhập"
            font.pixelSize: 30
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            color: "black"
        }

        // Username Field
        TextField {
            id: loginUsername
            placeholderText: "Tên đăng nhập"
            width: 400
            height: 40
            font.pixelSize: 16
        }

        // Password Field
        Column {
            spacing: 5

            TextField {
                id: loginPassword
                placeholderText: "Mật khẩu"
                width: 400
                height: 40
                font.pixelSize: 16
                echoMode: isShowPassword ? TextField.Normal : TextField.Password
            }

            // CheckBox show / hide password
            CheckBox {
                id: pwCheck
                text: "Hiện mật khẩu"
                checked: false

                onCheckedChanged: {
                    isShowPassword = checked
                }
            }
        }

        // Login Button
        MenuButton {
            text: "Đăng nhập"
            width: 400
            onClicked: {
                if (loginUsername.text === "" || loginPassword.text === "") {
                    notifyErrPopup.popMessage = "Vui lòng điền đầy đủ"
                    notifyErrPopup.open()
                } else {
                    waitPopup.popMessage = "Đang đăng nhập..."
                    waitPopup.open()

                    act = "login"
                    backEnd.signIn(loginUsername.text, loginPassword.text)
                }
            }
        }

        // Register Button
        MenuButton {
            text: "Đăng ký"
            width: 400
            onClicked: {
                stackView.push("SignUpPage.qml", { "backEnd": backEnd })
            }
        }

        // Back Button
        MenuButton {
            text: "Quay lại"
            width: 400
            onClicked: {
                backEnd.disconnectToServer()
                stackView.replace("MenuStart.qml")
            }
        }
    }
}
