import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import Edu_App.BackEnd 1.0

Page {
    id: roomStatisticsPage
    width: 1280
    height: 960

    property var stackView
    property BackEnd backEnd
    property string room_id: ""
    property string room_code: ""

    Component.onCompleted: {
        backEnd.getRoomStatisticsData(room_id)
    }

    background: Rectangle { color: "#E8F3FF" }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 30
        spacing: 20

        // Header
        Text {
            text: "THỐNG KÊ PHÒNG"
            font.pixelSize: 28
            font.bold: true
            color: "#2E3A59"
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: "Mã phòng: " + (room_code !== "" ? room_code : room_id)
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
                spacing: 50

                // Total participants
                Column {
                    spacing: 5
                    Text {
                        text: backEnd.room_statistics.length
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
                            if (backEnd.room_statistics.length === 0) return "0"
                            var total = 0
                            var maxTotal = 0
                            for (var i = 0; i < backEnd.room_statistics.length; i++) {
                                total += backEnd.room_statistics[i].score
                                maxTotal += backEnd.room_statistics[i].total
                            }
                            if (maxTotal === 0) return "0%"
                            return Math.round(total * 100 / maxTotal) + "%"
                        }
                        font.pixelSize: 36
                        font.bold: true
                        color: "#4CAF50"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                    Text {
                        text: "Trung bình"
                        font.pixelSize: 14
                        color: "#666"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                }

                // Highest score
                Column {
                    spacing: 5
                    Text {
                        text: {
                            if (backEnd.room_statistics.length === 0) return "0"
                            var max = 0
                            for (var i = 0; i < backEnd.room_statistics.length; i++) {
                                var percent = backEnd.room_statistics[i].score * 100 / backEnd.room_statistics[i].total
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
                        text: "Cao nhất"
                        font.pixelSize: 14
                        color: "#666"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                }
            }
        }

        // Score Distribution Chart
        Rectangle {
            Layout.fillWidth: true
            height: 200
            color: "white"
            radius: 15
            border.color: "#DDD"

            Column {
                anchors.fill: parent
                anchors.margins: 15
                spacing: 10

                Text {
                    text: "Phân bố điểm số"
                    font.pixelSize: 16
                    font.bold: true
                    color: "#333"
                }

                Row {
                    width: parent.width
                    height: parent.height - 40
                    spacing: 5

                    Repeater {
                        model: 10 // 0-10%, 10-20%, ... 90-100%

                        Rectangle {
                            width: (parent.width - 45) / 10
                            height: {
                                // Count scores in this range
                                var count = 0
                                var rangeMin = index * 10
                                var rangeMax = (index + 1) * 10
                                for (var i = 0; i < backEnd.room_statistics.length; i++) {
                                    var percent = backEnd.room_statistics[i].score * 100 / backEnd.room_statistics[i].total
                                    if (percent >= rangeMin && percent < rangeMax) count++
                                    if (index === 9 && percent === 100) count++ // Include 100%
                                }
                                var maxHeight = parent.height - 30
                                if (backEnd.room_statistics.length === 0) return 5
                                return Math.max(5, count * maxHeight / backEnd.room_statistics.length)
                            }
                            color: {
                                if (index < 5) return "#F44336" // Red for < 50%
                                if (index < 7) return "#FF9800" // Orange for 50-70%
                                return "#4CAF50" // Green for >= 70%
                            }
                            radius: 3
                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: 25

                            Text {
                                text: (index * 10) + "%"
                                font.pixelSize: 9
                                color: "#666"
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.top: parent.bottom
                                anchors.topMargin: 3
                            }
                        }
                    }
                }
            }
        }

        // Results List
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
                    text: "Kết quả chi tiết"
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
                            width: parent.width * 0.25
                            text: "Người dùng"
                            font.bold: true
                            font.pixelSize: 14
                            color: "#333"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                        Text {
                            width: parent.width * 0.2
                            text: "Điểm"
                            font.bold: true
                            font.pixelSize: 14
                            color: "#333"
                            anchors.verticalCenter: parent.verticalCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                        Text {
                            width: parent.width * 0.15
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
                    model: backEnd.room_statistics

                    delegate: Rectangle {
                        width: parent ? parent.width : 0
                        height: 40
                        color: index % 2 === 0 ? "#FAFAFA" : "white"
                        radius: 5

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
                            Text {
                                width: parent.width * 0.25
                                text: modelData.username
                                font.pixelSize: 14
                                color: "#333"
                                anchors.verticalCenter: parent.verticalCenter
                                elide: Text.ElideRight
                            }
                            Text {
                                width: parent.width * 0.2
                                text: modelData.score + " / " + modelData.total
                                font.pixelSize: 14
                                font.bold: true
                                color: "#1565C0"
                                anchors.verticalCenter: parent.verticalCenter
                                horizontalAlignment: Text.AlignHCenter
                            }
                            Rectangle {
                                width: parent.width * 0.15
                                height: 24
                                anchors.verticalCenter: parent.verticalCenter
                                color: {
                                    var percent = modelData.score * 100 / modelData.total
                                    if (percent < 50) return "#FFEBEE"
                                    if (percent < 70) return "#FFF3E0"
                                    return "#E8F5E9"
                                }
                                radius: 12

                                Text {
                                    anchors.centerIn: parent
                                    text: Math.round(modelData.score * 100 / modelData.total) + "%"
                                    font.pixelSize: 12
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
                    Text {
                        anchors.centerIn: parent
                        text: "Chưa có lượt thi nào hoàn thành"
                        font.pixelSize: 16
                        color: "#999"
                        visible: backEnd.room_statistics.length === 0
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
