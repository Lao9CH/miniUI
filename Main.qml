import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Effects

Window {
    width: 800
    height: 600
    visible: true
    title: "Modern C++ UI Demo"
    color: "#1e1e2e" // 深色背景

    // 1. 动态背景装饰
    Rectangle {
        id: backgroundBlob
        width: 400; height: 400
        radius: 200
        color: "#7f5af0" // 紫色光晕
        opacity: 0.4
        x: 100; y: 50
        
        // 背景动画：缓慢呼吸效果
        SequentialAnimation on scale {
            loops: Animation.Infinite
            NumberAnimation { to: 1.1; duration: 4000; easing.type: Easing.InOutQuad }
            NumberAnimation { to: 1.0; duration: 4000; easing.type: Easing.InOutQuad }
        }
        SequentialAnimation on x {
            loops: Animation.Infinite
            NumberAnimation { to: 150; duration: 5000; easing.type: Easing.InOutSine }
            NumberAnimation { to: 100; duration: 5000; easing.type: Easing.InOutSine }
        }
    }

    Rectangle {
        width: 300; height: 300
        radius: 150
        color: "#2cb67d" // 绿色光晕
        opacity: 0.3
        x: 450; y: 300
    }

    // 2. 主卡片 (Glassmorphism 风格)
    Rectangle {
        id: card
        width: 360
        height: 420
        anchors.centerIn: parent
        radius: 24
        
        // 模拟磨砂玻璃：半透明背景 + 边框
        color: Qt.rgba(255, 255, 255, 0.05)
        border.color: Qt.rgba(255, 255, 255, 0.1)
        border.width: 1

        // 简单的阴影
        layer.enabled: true
        layer.effect: MultiEffect {
            shadowEnabled: true
            shadowColor: "#000000"
            shadowBlur: 1.0
            shadowOpacity: 0.5
            shadowVerticalOffset: 10
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 40
            spacing: 20

            // 标题
            Text {
                text: "Welcome Back"
                color: "#fffffe"
                font.pixelSize: 28
                font.bold: true
                Layout.alignment: Qt.AlignHCenter
            }

            Text {
                text: "Please sign in to continue"
                color: "#94a1b2"
                font.pixelSize: 14
                Layout.alignment: Qt.AlignHCenter
                Layout.bottomMargin: 20
            }

            // 输入框 1
            TextField {
                Layout.fillWidth: true
                placeholderText: "Username"
                color: "#fffffe"
                background: Rectangle {
                    color: Qt.rgba(0,0,0,0.2)
                    radius: 12
                    border.color: parent.activeFocus ? "#7f5af0" : "transparent"
                    border.width: 2
                }
                font.pixelSize: 16
                leftPadding: 16
            }

            // 输入框 2
            TextField {
                Layout.fillWidth: true
                placeholderText: "Password"
                echoMode: TextInput.Password
                color: "#fffffe"
                background: Rectangle {
                    color: Qt.rgba(0,0,0,0.2)
                    radius: 12
                    border.color: parent.activeFocus ? "#7f5af0" : "transparent"
                    border.width: 2
                }
                font.pixelSize: 16
                leftPadding: 16
            }

            Item { Layout.fillHeight: true } // 弹簧填充

            // 漂亮的按钮
            Rectangle {
                id: btn
                Layout.fillWidth: true
                height: 50
                radius: 12
                color: "#7f5af0"

                Text {
                    anchors.centerIn: parent
                    text: "Sign In"
                    color: "#fffffe"
                    font.bold: true
                    font.pixelSize: 16
                }

                // 鼠标交互区域
                MouseArea {
                    id: mouseArea
                    anchors.fill: parent
                    hoverEnabled: true
                    onClicked: {
                        console.log("Login clicked!")
                        btnScaleAnim.start()
                    }
                }

                // 交互动画
                scale: mouseArea.pressed ? 0.95 : (mouseArea.containsMouse ? 1.02 : 1.0)
                Behavior on scale { NumberAnimation { duration: 100; easing.type: Easing.OutQuad } }
                
                // 颜色渐变动画
                Behavior on color { ColorAnimation { duration: 200 } }
                states: State {
                    when: mouseArea.containsMouse
                    PropertyChanges { target: btn; color: "#6842d6" }
                }

                // 点击时的弹跳动画
                SequentialAnimation {
                    id: btnScaleAnim
                    NumberAnimation { target: btn; property: "scale"; to: 0.9; duration: 50 }
                    NumberAnimation { target: btn; property: "scale"; to: 1.0; duration: 100; easing.type: Easing.OutBounce }
                }
            }
        }
    }
}
