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
    pageName:        qsTr("Swarm")
    Swarm {
        id: swarm // 如果你在C++中已经创建了Swarm对象并将其添加到上下文中，这里使用它的id
    }
    Label {
        id: uav1
        x: 0
        y: 50
        width: 60
        height: 38
        color: "#f5f3f3"
        text: qsTr("UAV1")
    }
    Label {
        id: uav1_pos_x
        x: 0
        y: 70
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("px:")
    }
    Label {
        id: uav1_pos_x1
        x: 20
        y: 70
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.x[0].toFixed(2)
    }
    Label {
        id: uav1_pos_y
        x: 0
        y: 85
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("py:")
    }
    Label {
        id: uav1_pos_y1
        x: 20
        y: 85
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.y[0].toFixed(2)
    }
    Label {
        id: uav1_pos_z
        x: 0
        y: 100
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("pz:")
    }
    Label {
        id: uav1_pos_z1
        x: 20
        y: 100
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.z[0].toFixed(2)
    }
    Label {
        id: uav1_vel_x
        x: 0
        y: 120
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("vx:")
    }
    Label {
        id: uav1_pos_vx1
        x: 20
        y: 120
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.vx[0].toFixed(2)
    }
    Label {
        id: uav1_vel_y
        x: 0
        y: 135
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("vy:")
    }
    Label {
        id: uav1_pos_vy1
        x: 20
        y: 135
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.vy[0].toFixed(2)
    }
    Label {
        id: uav1_vel_z
        x: 0
        y: 150
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("vz:")
    }
    Label {
        id: uav1_pos_vz1
        x: 20
        y: 150
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.vz[0].toFixed(2)
    }




    Label {
        id: uav2
        x: 80
        y: 50
        width: 60
        height: 38
        color: "#f5f3f3"
        text: qsTr("UAV2")
    }
    Label {
        id: uav2_pos_x
        x: 80
        y: 70
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("px:")
    }
    Label {
        id: uav2_pos_x1
        x: 100
        y: 70
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.x[1].toFixed(2)
    }
    Label {
        id: uav2_pos_y
        x: 80
        y: 85
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("py:")
    }
    Label {
        id: uav2_pos_y1
        x: 100
        y: 85
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.y[1].toFixed(2)
    }
    Label {
        id: uav2_pos_z
        x: 80
        y: 100
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("pz:")
    }
    Label {
        id: uav2_pos_z1
        x: 100
        y: 100
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.z[1].toFixed(2)
    }
    Label {
        id: uav2_vel_x
        x: 80
        y: 120
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("vx:")
    }
    Label {
        id: uav2_pos_vx1
        x: 100
        y: 120
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.vx[1].toFixed(2)
    }
    Label {
        id: uav2_vel_y
        x: 80
        y: 135
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("vy:")
    }
    Label {
        id: uav2_pos_vy1
        x: 100
        y: 135
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.vy[1].toFixed(2)
    }
    Label {
        id: uav2_vel_z
        x: 80
        y: 150
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("vz:")
    }
    Label {
        id: uav2_pos_vz1
        x: 100
        y: 150
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.vz[1].toFixed(2)
    }


    Label {
        id: uav3
        x: 160
        y: 50
        width: 60
        height: 38
        color: "#f5f3f3"
        text: qsTr("UAV3")
    }
    Label {
        id: uav3_pos_x
        x: 160
        y: 70
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("px:")
    }
    Label {
        id: uav3_pos_x1
        x: 180
        y: 70
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.x[2].toFixed(2)
    }
    Label {
        id: uav3_pos_y
        x: 160
        y: 85
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("py:")
    }
    Label {
        id: uav3_pos_y1
        x: 180
        y: 85
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.y[2].toFixed(2)
    }
    Label {
        id: uav3_pos_z
        x: 160
        y: 100
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("pz:")
    }
    Label {
        id: uav3_pos_z1
        x: 180
        y: 100
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.z[2].toFixed(2)
    }
    Label {
        id: uav3_vel_x
        x: 160
        y: 120
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("vx:")
    }
    Label {
        id: uav3_pos_vx1
        x: 180
        y: 120
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.vx[2].toFixed(2)
    }
    Label {
        id: uav3_vel_y
        x: 160
        y: 135
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("vy:")
    }
    Label {
        id: uav3_pos_vy1
        x: 180
        y: 135
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.vy[2].toFixed(2)
    }
    Label {
        id: uav3_vel_z
        x: 160
        y: 150
        width: 30
        height: 19
        color: "#f5f3f3"
        text: qsTr("vz:")
    }
    Label {
        id: uav3_pos_vz1
        x: 180
        y: 150
        width: 30
        height: 19
        color: "#f5f3f3"
        text: swarm.vz[2].toFixed(2)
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
        color: "#f5f3f3"
        text: qsTr("接收")
    }

//    TextEdit {
//        id: textEdit3
//        x: 286
//        y: 354
//        width: 80
//        height: 19
//        color: "#f5f3f3"
//        text: test_mavlink.test1
//        font.pixelSize: 12
//    }

//    TextEdit {
//        id: textEdit4
//        x: 286
//        y: 391
//        width: 80
//        height: 19
//        color: "#f5f3f3"
//        text: test_mavlink.test2
//        font.pixelSize: 12
//    }

//    TextEdit {
//        id: textEdit5
//        x: 286
//        y: 424
//        width: 80
//        height: 19
//        color: "#f5f3f3"
//        text:test_mavlink.test3
//        font.pixelSize: 12
//    }



    // Component
} // AnalyzePage

