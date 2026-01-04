import QtQuick 2.12
import QtQuick.Controls 2.5

Item {
    id: countdownItem
    width: 100
    height: 100

    property var backEnd

    property real angle: 0
    property int radius: 45
    property bool stopped: false

    property int time: 0        // Đầu vào là PHÚT (Ví dụ: 19)
    property int totalTime: 1
    
    signal timeout()

    // ===== 1. BACKGROUND STYLE =====
    Rectangle {
        anchors.fill: parent
        radius: 10
        color: "#FFFFFF"
        border.width: 1
        border.color: "#BBBBBB"
    }

    // ===== 2. LOGIC GIỮ NGUYÊN (Chỉ xử lý số liệu) =====
    Timer {
        id: timer
        interval: 1000
        repeat : true
        running: false
        onTriggered: {
            if (!stopped) {
                // Góc quay tính trên tổng số GIÂY
                var step = 360.0 / totalTime
                angle += step

                time -= 1 // Trừ dần từng giây
                console.log("CountDown current time:", time) // Thêm log để debug
                canvas.requestPaint()

                if (time <= 0){
                    stopped = true
                    timer.stop()
                    angle = 360
                    canvas.requestPaint()
                    countdownItem.timeout() // Phát tín hiệu hết giờ
                }
            }
        }
    }

    // ===== 3. LAYOUT CENTER =====
    Column {
        anchors.centerIn: parent
        spacing: 5

        Item {
            width: radius * 2 + 20
            height: radius * 2 + 20
            anchors.horizontalCenter: parent.horizontalCenter

            Canvas {
                id: canvas
                rotation: -90
                anchors.fill: parent
                onPaint: {
                    var ctx = getContext("2d");
                    var cx = width / 2;
                    var cy = height / 2;

                    ctx.clearRect(0, 0, width, height);

                    // Vẽ vòng tròn nền
                    ctx.beginPath();
                    ctx.arc(cx, cy, radius, 0, 2*Math.PI, false);
                    ctx.lineWidth = 14;
                    ctx.strokeStyle = "#EEEEEE";
                    ctx.stroke();

                    // Vẽ vòng tròn tiến độ
                    ctx.beginPath();
                    var currentAngle = (angle > 360) ? 360 : angle;
                    ctx.arc(cx, cy, radius, 0, (360 - currentAngle) * Math.PI/180, false);
                    ctx.lineWidth = 14;
                    ctx.strokeStyle = "#3eefff";
                    ctx.lineCap = "round"
                    ctx.stroke();
                }
            }

            Text {
                id: timeLabel
                // SỬA: Format hiển thị dạng HH:mm:ss thay vì MM:SS
                text: {
                    var h = Math.floor(time / 3600)
                    var m = Math.floor((time % 3600) / 60)
                    var s = time % 60
                    return (h > 0 ? (h < 10 ? "0" + h : h) + ":" : "") + 
                           (m < 10 ? "0" + m : m) + ":" + 
                           (s < 10 ? "0" + s : s)
                }

                font.pointSize: 12 // Giảm size chữ để vừa format HH:mm:ss
                font.family : "roboto"
                font.bold: true
                color: "black"
                anchors.centerIn: parent
            }
        }
    }

    // ===== CÁC HÀM ĐIỀU KHIỂN =====

    function start() {
        stopped = false
        if (totalTime > 0) {
            angle = (1.0 - (time / totalTime)) * 360.0
        } else {
            angle = 0
        }
        canvas.requestPaint()
        timer.start()
    }

    function stop() {
        stopped = true
        timer.stop()
    }

    function continueCountDown() {
        if (time > 0) {
            stopped = false
            timer.start()
        }
    }
}
