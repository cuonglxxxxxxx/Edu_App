import QtQuick 2.12
import QtQuick.Controls 2.5

Item{
  width: 640
  height: 480

  property var startY
  property var textBtn1
  property var textBtn2
  property var textBtn3
  property var textBtn4
  property bool btnMoveDown : false
  property bool btnMoveUp : false
  property var funcBtn1Click
  property var funcBtn2Click
  property var funcBtn3Click
  property var funcBtn4Click
  property bool _visible : false

  visible: _visible

  SelectButton {
    id: btn1
    y : startY
    anchors.horizontalCenter: parent.horizontalCenter
    text : textBtn1

    onClick: {
      funcBtn1Click()
    }
  }

  SelectButton {
    id: btn2
    y : startY
    anchors.horizontalCenter: parent.horizontalCenter
    text : textBtn2

    onClick: {
      funcBtn2Click()
    }
  }

  SelectButton {
    id : btn3
    y : startY
    anchors.horizontalCenter: parent.horizontalCenter
    text : textBtn3

    onClick: {
      funcBtn3Click()
    }
  }

  SelectButton {
    id: btn4
    y : startY
    anchors.horizontalCenter: parent.horizontalCenter
    text : textBtn4

    onClick: {
      funcBtn4Click()
    }
  }

  function resetBtnToStartY(){
    btn1.y = startY
    btn2.y = startY
    btn3.y = startY
    btn4.y = startY
  }

}
