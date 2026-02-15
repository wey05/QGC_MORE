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
import SimpleTest 1.0

import QtLocation       5.3
import QtPositioning    5.3
import QtQuick.Window   2.2

import QGroundControl.FlightMap         1.0
import QGroundControl.ShapeFileHelper   1.0
import QGroundControl.Airspace          1.0
import QGroundControl.Airmap            1.0


import QtQuick                              2.11
import QtQuick.Controls                     2.4
import QGroundControl.MultiVehicleManager   1.0




AnalyzePage {
    id:              mavlinkConsolePage
    pageComponent:   pageComponent
    pageName:        qsTr("SimpleTest")

property var    _planMasterController:      globals.planMasterControllerPlanView
property var    _missionController:                 _planMasterController.missionController


    function insertSimpleItemAfterCurrent(coordinate) {
        var nextIndex = _missionController.currentPlanViewVIIndex + 1
        _missionController.insertSimpleMissionItem(coordinate, nextIndex, true /* makeCurrentItem */)
    }

    function insertTakeItemAfterCurrent() {
        var nextIndex = _missionController.currentPlanViewVIIndex + 1
        _missionController.insertTakeoffItem(mapCenter(), nextIndex, true /* makeCurrentItem */)
    }

    QGCComboBox {

        anchors.verticalCenter: parent.verticalCenter
        font.pointSize:         ScreenTools.mediumFontPointSize
        currentIndex:           -1
        sizeToContents:         true
        model:                  _vehicleModel

        property bool showIndicator: _multipleVehicles

        property var    _activeVehicle:     QGroundControl.multiVehicleManager.activeVehicle
        property bool   _multipleVehicles:  QGroundControl.multiVehicleManager.vehicles.count > 1
        property var    _vehicleModel:      [ ]

        Connections {
            target:         QGroundControl.multiVehicleManager.vehicles
            onCountChanged:  _updateVehicleModel()
        }

        Component.onCompleted:      _updateVehicleModel()
        on_ActiveVehicleChanged:    _updateVehicleModel()

        function _updateVehicleModel() {
            var newCurrentIndex = -1
            var newModel = [ ]
            if (_multipleVehicles) {
                for (var i = 0; i < QGroundControl.multiVehicleManager.vehicles.count; i++) {
                    var vehicle = QGroundControl.multiVehicleManager.vehicles.get(i)
                    newModel.push(qsTr("Vehicle") + " " + vehicle.id)

                    if (vehicle.id === _activeVehicle.id) {
                        newCurrentIndex = i
                    }
                }
            }
            currentIndex = -1
            _vehicleModel = newModel
            currentIndex = newCurrentIndex
        }

        onActivated: {
            var vehicleId = textAt(index).split(" ")[1]
            var vehicle = QGroundControl.multiVehicleManager.getVehicleById(vehicleId)
            QGroundControl.multiVehicleManager.activeVehicle = vehicle
        }
    }


    FlightMap {
        id:                         editorMap
    }

    QGCButton {
        id:          uploadButton1
        text:        qsTr("Upload")
        onClicked:
        {
 var vehicle = QGroundControl.multiVehicleManager.vehicles.get(3)
            QGroundControl.multiVehicleManager.activeVehicle = vehicle
            var coordinate=editorMap.toCoordinate(Qt.point(1, 1), false /* clipToViewPort */)
            coordinate.latitude = "1"
            coordinate.longitude = "1"
            insertTakeItemAfterCurrent()
            insertSimpleItemAfterCurrent(coordinate)
            _planMasterController.upload()
        }
    }



    SimpleTest {
       id: _SimpleTest
    }

    Connections
    {
        target: _SimpleTest
        function on_testChanged()
        {
        _SimpleTest.test2="c"
    }
    }

    TextEdit {
        id: textEdit
        x: 1285
        y: 189
        width: 81
        height: 25
        color: "#f5f3f3"
        text: qsTr(_SimpleTest.test1)
        font.family: "Times New Roman"
        font.pixelSize: 12
    }
    TextEdit {
        id: textEdit1
        x: 1285
        y: 229
        width: 81
        height: 25
        color: "#f5f3f3"
        text: qsTr(_SimpleTest.test2)
        font.family: "Times New Roman"
        font.pixelSize: 12
    }
    Button {
        id: button
        x: 1372
        y: 189
        text: qsTr("发送")
        onClicked: {
       _SimpleTest.test1="C"
        }
    }
    QGCCheckBox {
        id:         check1
        x:100
        y:100
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check2
        x:100
        y:120
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check3
        x:100
        y:140
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check4
        x:100
        y:160
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check5
        x:100
        y:180
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check6
        x:100
        y:200
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check7
        x:100
        y:220
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check8
        x:100
        y:240
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }




    QGCCheckBox {
        id:         check11
        x:120
        y:100
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check12
        x:120
        y:120
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check13
        x:120
        y:140
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check14
        x:120
        y:160
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check15
        x:120
        y:180
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check16
        x:120
        y:200
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check17
        x:120
        y:220
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check18
        x:120
        y:240
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }




    QGCCheckBox {
        id:         check21
        x:140
        y:100
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check22
        x:140
        y:120
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check23
        x:140
        y:140
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check24
        x:140
        y:160
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check25
        x:140
        y:180
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check26
        x:140
        y:200
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check27
        x:140
        y:220
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check28
        x:140
        y:240
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }



    QGCCheckBox {
        id:         check31
        x:160
        y:100
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check32
        x:160
        y:120
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check33
        x:160
        y:140
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check34
        x:160
        y:160
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check35
        x:160
        y:180
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check36
        x:160
        y:200
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check37
        x:160
        y:220
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check38
        x:160
        y:240
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }





    QGCCheckBox {
        id:         check41
        x:180
        y:100
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check42
        x:180
        y:120
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check43
        x:180
        y:140
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check44
        x:180
        y:160
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check45
        x:180
        y:180
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check46
        x:180
        y:200
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check47
        x:180
        y:220
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check48
        x:180
        y:240
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }




    QGCCheckBox {
        id:         check51
        x:200
        y:100
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check52
        x:200
        y:120
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check53
        x:200
        y:140
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check54
        x:200
        y:160
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check55
        x:200
        y:180
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check56
        x:200
        y:200
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check57
        x:200
        y:220
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check58
        x:200
        y:240
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }



    QGCCheckBox {
        id:         check61
        x:220
        y:100
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check62
        x:220
        y:120
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check63
        x:220
        y:140
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check64
        x:220
        y:160
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check65
        x:220
        y:180
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check66
        x:220
        y:200
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check67
        x:220
        y:220
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check68
        x:220
        y:240
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }




    QGCCheckBox {
        id:         check71
        x:240
        y:100
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check72
        x:240
        y:120
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check73
        x:240
        y:140
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check74
        x:240
        y:160
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check75
        x:240
        y:180
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check76
        x:240
        y:200
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check77
        x:240
        y:220
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }
    QGCCheckBox {
        id:         check78
        x:240
        y:240
        checked:    missionItem.speedSection.specifyFlightSpeed
        onClicked:   missionItem.speedSection.specifyFlightSpeed = checked
    }






}


