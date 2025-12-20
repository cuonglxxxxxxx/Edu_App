import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import Edu_App.BackEnd 1.0

ApplicationWindow {
    id: rootWindow
    visible: true
    width: 1280
    height: 960
    title: "Edu_App"

    property string act : "none"
    property bool connectFail : false
    property string loginStatus : "none"
    property string signupStatus : "none"

    property color backGroundColor : "#394454"
    property color mainAppColor: "#6fda9c"
    property color mainTextColor: "#f0f0f0"
    property color errPopupBackGroundColor: "#b44"
    property color popupTextColor: "#ffffff"

    BackEnd{
            id: backEnd

            onConnectSuccess: {
                rootWindow.connectFail = false
            }

            onConnectFail: {
                rootWindow.connectFail = true
            }

            onLoginSuccess: {
                rootWindow.loginStatus = "LOGIN_SUCCESS"
            }

            onLoggedIn: {
                rootWindow.loginStatus = "LOGGED_IN"
            }

            onAccountBlocked: {
                rootWindow.loginStatus = "ACCOUNT_BLOCKED"
            }

            onAccountNotExist: {
                rootWindow.loginStatus = "ACCOUNT_NOT_EXIST"
            }

            onWrongPassword: {
                rootWindow.loginStatus = "WRONG_PASSWORD"
            }

            onSignupSuccess: {
                rootWindow.signupStatus = "SIGNUP_SUCCESS"
            }

            onAccountExist: {
                rootWindow.signupStatus = "ACCOUNT_EXIST"
            }
        }

    MenuMain{
        id: menuMain
        sTatus: 0
    }

    Component.onCompleted: {
        stackView.push("MenuStart.qml", { backEnd: backEnd })
    }

    StackView{
        id: stackView
        anchors.fill: parent
        property var homePage: menuMain
    }

    Popup {
        id: notifyErrPopup
        property alias popMessage: notifyErrMessage.text

        background: Rectangle {
            implicitWidth: rootWindow.width
            implicitHeight: 60
            color: errPopupBackGroundColor
        }
        y: (rootWindow.height - 60)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnPressOutside
        Text {
            id: notifyErrMessage
            anchors.centerIn: parent
            font.pointSize: 12
            color: popupTextColor
        }
        onOpened: notifyErrPopupClose.start()
    }

    Popup {
        id: waitPopup
        modal: true
        closePolicy: Popup.NoAutoClose
        width: 200
        height: 120

        property alias popMessage: message.text

        background: Rectangle {
            color: "#ffffff"
            radius: 10
            border.color: "#3A86FF"
            border.width: 2
        }
        anchors.centerIn: Overlay.overlay

        Column {
            anchors.centerIn: parent
            spacing: 10
            Text {
                id: message
                text: ""
                font.pointSize: 14
                font.family: "roboto"
                color: "#3A86FF"
                horizontalAlignment: Text.AlignHCenter
            }
        }
        onOpened:waitPopupClose.start()
    }

    Popup {
        id: notifySuccessPopup
        property alias popMessage: notifySuccessMessage.text

        background: Rectangle {
            implicitWidth: rootWindow.width
            implicitHeight: 60
            color: mainAppColor
        }
        y: (rootWindow.height - 60)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnPressOutside
        Text {
            id: notifySuccessMessage
            anchors.centerIn: parent
            font.pointSize: 12
            color: popupTextColor
        }
        onOpened: notifySuccessPopupClose.start()
    }

    Timer {
        id: notifySuccessPopupClose
        interval: 2000
        onTriggered: notifySuccessPopup.close()
    }

    Timer {
        id: notifyErrPopupClose
        interval: 2000
        onTriggered: notifyErrPopup.close()
    }

    Timer {
        id: waitPopupClose
        interval: 2000
        onTriggered:{
            waitPopup.close()
            if(act == "connect2server"){
                if (connectFail == true) {
                    notifyErrPopup.popMessage = "Không thể kết nối đến máy chủ"
                    notifyErrPopup.open()
                }
                else if (connectFail == false)
                {
                    stackView.push("LoginPage.qml", { "backEnd": backEnd })
                }
            }else if (act == "signup"){
                if (signupStatus == "SIGNUP_SUCCESS") {
                    notifySuccessPopup.popMessage = "Đăng ký thành công"
                    notifySuccessPopup.open()
                }
                else if (signupStatus == "ACCOUNT_EXIST")
                {
                    notifyErrPopup.popMessage = "Tài khoản đã tồn tại"
                    notifyErrPopup.open()
                }
            }else if (act == "login"){
                if (loginStatus == "LOGIN_SUCCESS") {
                    backEnd.userNameChanged()
                    stackView.push(menuMain,{ "backEnd": backEnd })
                    menuMain.resetToDefaultProperties()
                }
                else if (loginStatus == "LOGGED_IN")
                {
                    notifyErrPopup.popMessage = "Tài khoản đã được đăng nhập ở nơi khác"
                    notifyErrPopup.open()
                }
                else if (loginStatus == "ACCOUNT_BLOCKED")
                {
                    notifyErrPopup.popMessage = "Tài khoản đã bị khóa"
                    notifyErrPopup.open()
                }
                else if (loginStatus == "ACCOUNT_NOT_EXIST")
                {
                    notifyErrPopup.popMessage = "Tài khoản không tồn tại"
                    notifyErrPopup.open()
                }
                else if (loginStatus == "WRONG_PASSWORD")
                {
                    notifyErrPopup.popMessage = "Sai mật khẩu"
                    notifyErrPopup.open()
                }
            }
        }
    }

}
