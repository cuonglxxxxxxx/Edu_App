import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: userHistoryPage
    width: 1280
    height: 960

    property var stackView
    property BackEnd backEnd

    Component.onCompleted: {
        backEnd.getUserHistoryData()
    }

    background: Rectangle { color: "#E8F3FF" }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 30
        spacing: 20

        // Header
        Text {
            text: "LỊCH SỬ THI"
            font.pixelSize: 28
            font.bold: true
            color: "#2E3A59"
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: "Xin chào, " + backEnd.user_name
            font.pixelSize: 18
            color: "#555"
            Layout.alignment: Qt.AlignHCenter
        }

        // Statistics Summary
        Rectangle {
            Layout.fillWidth: true
            height: 120
            color: "white"
            radius: 15
            border.color: "#DDD"

            RowLayout {
                anchors.centerIn: parent
                spacing: 60

                // Total tests
                Column {
                    spacing: 5
                    Text {
                        text: backEnd.user_history.length
                        font.pixelSize: 36
                        font.bold: true
                        color: "#1565C0"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                    Text {
                        text: "Lượt thi"
                        font.pixelSize: 14
                        color: "#666"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                }

                // Average score
                Column {
                    spacing: 5
                    Text {
                        text: {
                            if (backEnd.user_history.length === 0) return "0%"
                            var totalScore = 0
                            var totalQuestions = 0
                            for (var i = 0; i < backEnd.user_history.length; i++) {
                                totalScore += backEnd.user_history[i].score
                                totalQuestions += backEnd.user_history[i].total
                            }
                            if (totalQuestions === 0) return "0%"
                            return Math.round(totalScore * 100 / totalQuestions) + "%"
                        }
                        font.pixelSize: 36
                        font.bold: true
                        color: "#4CAF50"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                    Text {
                        text: "Điểm trung bình"
                        font.pixelSize: 14
                        color: "#666"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                }

                // Best score
                Column {
                    spacing: 5
                    Text {
                        text: {
                            if (backEnd.user_history.length === 0) return "0%"
                            var max = 0
                            for (var i = 0; i < backEnd.user_history.length; i++) {
                                var percent = backEnd.user_history[i].score * 100 / backEnd.user_history[i].total
                                if (percent > max) max = percent
                            }
                            return Math.round(max) + "%"
                        }
                        font.pixelSize: 36
                        font.bold: true
                        color: "#FF9800"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                    Text {
                        text: "Điểm cao nhất"
                        font.pixelSize: 14
                        color: "#666"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                }

                // Pass rate (>= 50%)
                Column {
                    spacing: 5
                    Text {
                        text: {
                            if (backEnd.user_history.length === 0) return "0%"
                            var passCount = 0
                            for (var i = 0; i < backEnd.user_history.length; i++) {
                                var percent = backEnd.user_history[i].score * 100 / backEnd.user_history[i].total
                                if (percent >= 50) passCount++
                            }
                            return Math.round(passCount * 100 / backEnd.user_history.length) + "%"
                        }
                        font.pixelSize: 36
                        font.bold: true
                        color: "#9C27B0"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                    Text {
                        text: "Tỉ lệ đạt"
                        font.pixelSize: 14
                        color: "#666"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                }
            }
        }

        // Progress Chart (Simple bar visualization)
        Rectangle {
            Layout.fillWidth: true
            height: 150
            color: "white"
            radius: 15
            border.color: "#DDD"

            Column {
                anchors.fill: parent
                anchors.margins: 15
                spacing: 10

                Text {
                    text: "10 bài thi gần nhất"
                    font.pixelSize: 16
                    font.bold: true
                    color: "#333"
                }

                Row {
                    width: parent.width
                    height: parent.height - 50
                    spacing: 8

                    Repeater {
                        model: Math.min(10, backEnd.user_history.length)

                        Rectangle {
                            width: (parent.width - 72) / 10
                            height: {
                                var record = backEnd.user_history[index]
                                var percent = record.score * 100 / record.total
                                return Math.max(10, percent * (parent.height - 25) / 100)
                            }
                            color: {
                                var record = backEnd.user_history[index]
                                var percent = record.score * 100 / record.total
                                if (percent < 50) return "#F44336"
                                if (percent < 70) return "#FF9800"
                                return "#4CAF50"
                            }
                            radius: 4
                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: 25

                            Text {
                                text: Math.round(backEnd.user_history[index].score * 100 / backEnd.user_history[index].total) + "%"
                                font.pixelSize: 9
                                color: "#666"
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.top: parent.bottom
                                anchors.topMargin: 3
                            }

                            ToolTip {
                                visible: mouseArea.containsMouse
                                text: backEnd.user_history[index].room_code + "\n" + 
                                      backEnd.user_history[index].score + "/" + backEnd.user_history[index].total
                            }

                            MouseArea {
                                id: mouseArea
                                anchors.fill: parent
                                hoverEnabled: true
                            }
                        }
                    }

                    // Empty placeholder if less than 10 tests
                    Repeater {
                        model: Math.max(0, 10 - backEnd.user_history.length)

                        Rectangle {
                            width: (parent.width - 72) / 10
                            height: 10
                            color: "#E0E0E0"
                            radius: 4
                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: 25

                            Text {
                                text: "-"
                                font.pixelSize: 9
                                color: "#999"
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.top: parent.bottom
                                anchors.topMargin: 3
                            }
                        }
                    }
                }
            }
        }

        // History List
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "white"
            radius: 15
            border.color: "#DDD"

            Column {
                anchors.fill: parent
                anchors.margins: 15
                spacing: 10

                Text {
                    text: "Danh sách lịch sử"
                    font.pixelSize: 16
                    font.bold: true
                    color: "#333"
                }

                // Header row
                Rectangle {
                    width: parent.width
                    height: 35
                    color: "#F5F5F5"
                    radius: 5

                    Row {
                        anchors.fill: parent
                        anchors.leftMargin: 10
                        anchors.rightMargin: 10
                        spacing: 10

                        Text {
                            width: parent.width * 0.05
                            text: "#"
                            font.bold: true
                            font.pixelSize: 14
                            color: "#333"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                        Text {
                            width: parent.width * 0.2
                            text: "Mã phòng"
                            font.bold: true
                            font.pixelSize: 14
                            color: "#333"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                        Text {
                            width: parent.width * 0.2
                            text: "Điểm số"
                            font.bold: true
                            font.pixelSize: 14
                            color: "#333"
                            anchors.verticalCenter: parent.verticalCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                        Text {
                            width: parent.width * 0.2
                            text: "Tỉ lệ"
                            font.bold: true
                            font.pixelSize: 14
                            color: "#333"
                            anchors.verticalCenter: parent.verticalCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                        Text {
                            width: parent.width * 0.3
                            text: "Thời gian"
                            font.bold: true
                            font.pixelSize: 14
                            color: "#333"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                }

                ListView {
                    width: parent.width
                    height: parent.height - 70
                    clip: true
                    spacing: 5
                    model: backEnd.user_history

                    delegate: Rectangle {
                        width: parent ? parent.width : 0
                        height: 45
                        color: index % 2 === 0 ? "#FAFAFA" : "white"
                        radius: 5
                        border.color: "#EEE"
                        border.width: 1

                        Row {
                            anchors.fill: parent
                            anchors.leftMargin: 10
                            anchors.rightMargin: 10
                            spacing: 10

                            Text {
                                width: parent.width * 0.05
                                text: index + 1
                                font.pixelSize: 14
                                color: "#666"
                                anchors.verticalCenter: parent.verticalCenter
                            }

                            Rectangle {
                                width: parent.width * 0.2
                                height: 28
                                anchors.verticalCenter: parent.verticalCenter
                                color: "#E3F2FD"
                                radius: 4

                                Text {
                                    anchors.centerIn: parent
                                    text: modelData.room_code
                                    font.pixelSize: 13
                                    font.bold: true
                                    color: "#1565C0"
                                }
                            }

                            Text {
                                width: parent.width * 0.2
                                text: modelData.score + " / " + modelData.total
                                font.pixelSize: 16
                                font.bold: true
                                color: "#333"
                                anchors.verticalCenter: parent.verticalCenter
                                horizontalAlignment: Text.AlignHCenter
                            }

                            Rectangle {
                                width: parent.width * 0.2
                                height: 28
                                anchors.verticalCenter: parent.verticalCenter
                                color: {
                                    var percent = modelData.score * 100 / modelData.total
                                    if (percent < 50) return "#FFEBEE"
                                    if (percent < 70) return "#FFF3E0"
                                    return "#E8F5E9"
                                }
                                radius: 14

                                Text {
                                    anchors.centerIn: parent
                                    text: Math.round(modelData.score * 100 / modelData.total) + "%"
                                    font.pixelSize: 14
                                    font.bold: true
                                    color: {
                                        var percent = modelData.score * 100 / modelData.total
                                        if (percent < 50) return "#F44336"
                                        if (percent < 70) return "#FF9800"
                                        return "#4CAF50"
                                    }
                                }
                            }

                            Text {
                                width: parent.width * 0.3
                                text: modelData.completed_at
                                font.pixelSize: 12
                                color: "#666"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }
                    }

                    // Empty state
                    Column {
                        anchors.centerIn: parent
                        spacing: 10
                        visible: backEnd.user_history.length === 0

                        Text {
                            text: "📝"
                            font.pixelSize: 48
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                        Text {
                            text: "Bạn chưa tham gia bài thi nào!"
                            font.pixelSize: 16
                            color: "#999"
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                        Text {
                            text: "Hãy tham gia một bài thi để bắt đầu"
                            font.pixelSize: 14
                            color: "#AAA"
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                    }
                }
            }
        }

        // Back button
        MenuButton {
            Layout.fillWidth: true
            Layout.preferredHeight: 50
            text: "Quay lại"
            buttonColor: "#757575"
            onClick: stackView.pop()
        }
    }
}
