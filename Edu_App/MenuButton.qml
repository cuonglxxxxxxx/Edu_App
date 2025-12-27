import QtQuick 2.12
import QtQuick.Controls 2.5

Button {
  id : button
  width: 480
  height: 50
  flat: Boolean
  highlighted: Boolean

  property color buttonColor: "#0A0F1F" // Default color

  signal click()

  background: Rectangle {
          radius: 8
          color: button.buttonColor
          border.width: 2
          border.color: "#00D1FF"
  }
  contentItem: Text {
    font.bold: true
    font.pointSize: 15
    font.family: "roboto"
    verticalAlignment: Text.AlignVCenter
    horizontalAlignment: Text.AlignHCenter
    color: "#FFFFFF"
    text : button.text
  }

  onClicked: {
    button.click()
  }
}
