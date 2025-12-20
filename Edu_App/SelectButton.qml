import QtQuick 2.12
import QtQuick.Controls 2.5

Button {
  id : button
  width: 480
  height: 50

  signal click()

  contentItem: Text {
    font.bold: true
    font.pointSize: 15
    font.family: "roboto"
    verticalAlignment: Text.AlignVCenter
    horizontalAlignment: Text.AlignHCenter
    color: "white"
    text : button.text
  }

  onClicked: {
    clickSound.play()
    button.click()
  }
}
