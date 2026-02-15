import QtQuick          2.3
import QtQuick.Controls 1.2
import QtQuick.Dialogs  1.2
import QtQuick.Layouts      1.2

import QGroundControl               1.0
import QGroundControl.Palette       1.0
import QGroundControl.FactSystem    1.0
import QGroundControl.FactControls  1.0
import QGroundControl.Controls      1.0
import QGroundControl.ScreenTools   1.0
import QGroundControl.Controllers   1.0

AnalyzePage {
    id:              mavlinkConsolePage
    pageComponent:   pageComponent
    pageName:        qsTr("Mavlink Test")

    Mavlinktest {
       id: test_mavlink
    }

    TextEdit {
        id: textEdit
        x: 285
        y: 189
        width: 81
        height: 25
        color: "#f5f3f3"
        text: qsTr("TEST1")
        font.family: "Times New Roman"
        font.pixelSize: 12
    }

    Button {
        id: button
        x: 372
        y: 189
        text: qsTr("发送")
        onClicked: {
       test_mavlink._sendcom(textEdit.text,textEdit1.text,textEdit2.text)
        }
    }
    Button {
        id: button1
        x: 572
        y: 189
        text: qsTr("读取航点")
        onClicked: {
       test_mavlink.read_piont()
        }
    }
    TextEdit {
        id: read_point1
        x: 572
        y: 220
        width: 81
        height: 25
        color: "#f5f3f3"
        text: test_mavlink.points_readed
        font.family: "Times New Roman"
        font.pixelSize: 12
    }
    Button {
        id: button2
        x: 672
        y: 189
        text: qsTr("发送航点")
        onClicked: {
       test_mavlink.send_piont()
        }
    }
    TextEdit {
        id: uav_seq
        x: 672
        y: 220
        width: 81
        height: 25
        color: "#f5f3f3"
        text: test_mavlink.uav_seq
        font.family: "Times New Roman"
        font.pixelSize: 12
    }
    Label {
        id: label1
        x: 610
        y: 251
        width: 30
        height: 19
        text: qsTr("地面站发送")
    }
    TextEdit {
        id: points_sended
        x: 672
        y: 251
        width: 81
        height: 25
        color: "#f5f3f3"
        text: test_mavlink.points_sended
        font.family: "Times New Roman"
        font.pixelSize: 12
    }
    Label {
        id: label2
        x: 610
        y: 282
        width: 30
        height: 19
        text: qsTr("飞控接收")
    }
    TextEdit {
        id: uav_recived
        x: 672
        y: 282
        width: 81
        height: 25
        color: "#f5f3f3"
        text: test_mavlink.uav_recived
        font.family: "Times New Roman"
        font.pixelSize: 12
    }
    Button {
        id: button3
        x: 772
        y: 189
        text: qsTr("开始编队")
        onClicked: {
       test_mavlink.start_swarm()
        }
    }
    Button {
        id: button4
        x: 872
        y: 189
        text: qsTr("set gps ori")
        onClicked: {
       test_mavlink.set_gps_origin(lat.text,lon.text,alt.text)
        }
    }
    TextEdit {
        id: lat
        x: 872
        y: 282
        width: 81
        height: 25
        color: "#f5f3f3"
        text: qsTr("lat")
        font.family: "Times New Roman"
        font.pixelSize: 12
    }
    TextEdit {
        id: lon
        x: 872
        y: 220
        width: 81
        height: 25
        color: "#f5f3f3"
        text: qsTr("lon")
        font.pixelSize: 12
    }

    TextEdit {
        id: alt
        x: 872
        y: 251
        width: 81
        height: 25
        color: "#f5f3f3"
        text: qsTr("alt")
        font.pixelSize: 12
    }


    TextEdit {
        id: textEdit1
        x: 285
        y: 220
        width: 81
        height: 25
        color: "#f5f3f3"
        text: qsTr("TEST2")
        font.pixelSize: 12
    }

    TextEdit {
        id: textEdit2
        x: 285
        y: 251
        width: 81
        height: 25
        color: "#f5f3f3"
        text: qsTr("TEST3")
        font.pixelSize: 12
    }

    Label {
        id: label
        x: 285
        y: 317
        width: 30
        height: 19
        text: qsTr("接收")
    }

    TextEdit {
        id: textEdit3
        x: 286
        y: 354
        width: 80
        height: 19
        color: "#f5f3f3"
        text: test_mavlink.test1
        font.pixelSize: 12
    }

    TextEdit {
        id: textEdit4
        x: 286
        y: 391
        width: 80
        height: 19
        color: "#f5f3f3"
        text: test_mavlink.test2
        font.pixelSize: 12
    }

    TextEdit {
        id: textEdit5
        x: 286
        y: 424
        width: 80
        height: 19
        color: "#f5f3f3"
        text:test_mavlink.test3
        font.pixelSize: 12
    }



    // Component
} // AnalyzePage

