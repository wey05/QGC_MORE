import QtQuick 2.3
import QtQuick.Controls 1.2

import QGroundControl.FactSystem 1.0
import QGroundControl.FactControls 1.0
import QGroundControl.Controls 1.0
import QGroundControl.Palette 1.0


import QtQuick.Controls.Styles 1.4
import QGroundControl               1.0
import QGroundControl.ScreenTools   1.0
import QGroundControl.Controllers   1.0
Item {
    anchors.fill:   parent
    Mavlinktest {
       id: test_mavlink
    }
    FactPanelController { id: controller; }

    property Fact _camTriggerMode:  controller.getParameterFact(-1, "TRIG_MODE", false)
    property Fact _camTriggerInterface:  controller.getParameterFact(-1, "TRIG_INTERFACE", false)
    property Fact _camTriggerPol:   controller.getParameterFact(-1, "TRIG_POLARITY", false) // Don't bitch about missing as these only exist if trigger mode is enabled
    property Fact _auxPins:         controller.getParameterFact(-1, "TRIG_PINS",     false) // Ditto
    property Fact _timeInterval:    controller.getParameterFact(-1, "TRIG_INTERVAL", false) // Ditto
    property Fact _distanceInterval:controller.getParameterFact(-1, "TRIG_DISTANCE", false) // Ditto

    Column {
        anchors.fill:       parent

        VehicleSummaryRow {
            labelText: qsTr("水平位置数据源")
            valueText: test_mavlink.posxy
        }

        VehicleSummaryRow {
            labelText: qsTr("高度数据源")
            valueText: test_mavlink.posz
        }

        VehicleSummaryRow {
            labelText:  qsTr("偏航数据源")
            valueText:  test_mavlink.yaw
        }

    }
}
