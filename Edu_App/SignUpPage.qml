import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.1
import Edu_App.BackEnd 1.0

Page {
    id: signUpPage
    width: 1280
    height: 960

    property BackEnd backEnd
    property bool isShowPassword: false
    property bool isShowPassword2: false

    background: Rectangle { color: "#E8F3FF" }

    Column {
        id: signUpColumn
        spacing: 20
        anchors.centerIn: parent

        Text {
            text: "Sign Up"
            font.pixelSize: 30
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            color: "black"
        }

        TextField {
            id: registerUsername
            placeholderText: "User name"
            width: 400
            height: 40
            font.pixelSize: 16
        }

        Column {
            spacing: 5

            TextField {
                id: registerPassword
                placeholderText: "Password"
                width: 400
                height: 40
                font.pixelSize: 16
                echoMode: isShowPassword ? TextField.Normal : TextField.Password
            }

            CheckBox {
                text: "Show password"
                checked: false
                onCheckedChanged: isShowPassword = checked
            }
        }

        Column {
            spacing: 5

            TextField {
                id: registerPassword2
                placeholderText: "Confirm password"
                width: 400
                height: 40
                font.pixelSize: 16
                echoMode: isShowPassword2 ? TextField.Normal : TextField.Password
            }

            CheckBox {
                text: "Show password"
                checked: false
                onCheckedChanged: isShowPassword2 = checked
            }
        }

        Item { height: 10 }

        // BUTTON: SIGN UP
        MenuButton {
            text: "Sign Up"
            width: 400

            onClicked: {
                if (registerUsername.text === "" ||
                    registerPassword.text === "" ||
                    registerPassword2.text === "")
                {
                    notifyErrPopup.popMessage = "Please fill full"
                    notifyErrPopup.open()
                }
                else if (registerPassword.text !== registerPassword2.text) {
                    notifyErrPopup.popMessage = "Wrong password"
                    notifyErrPopup.open()
                }
                else {
                    waitPopup.popMessage = "SignUp ..."
                    waitPopup.open()
                    act = "signup"
                    backEnd.signUp(registerUsername.text, registerPassword.text)
                }
            }
        }

        // BUTTON: BACK TO LOGIN
        MenuButton {
            text: "Đăng nhập"
            width: 400

            onClicked: stackView.pop()
        }
    }
}
