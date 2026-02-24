/****************************************************************************
 *
 * (c) 2009-2020 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/

import QtQml.Models 2.12

import QGroundControl           1.0
import QGroundControl.Controls  1.0

ToolStripActionList {
    id: _root

    signal displayPreFlightChecklist

    model: [
        ToolStripAction {
            text:           qsTr("路线规划")
            iconSource:     "/qmlimages/image_add/mapPlan.png"
            onTriggered:    mainWindow.showPlanView()
        },
        PreFlightCheckListShowAction { onTriggered: displayPreFlightChecklist() },
        GuidedActionTakeoff { },
        GuidedActionLand { },
        GuidedActionRTL { },
        ToolStripAction {
            text:           qsTr("集结")
            iconSource:     "/qmlimages/image_add/Gather.png"
            onTriggered:    console.log("Gather button clicked")
        },
        GuidedActionPause { },
        GuidedActionActionList { },
        ToolStripAction {
            text:           qsTr("设置")
            iconSource:     "/qmlimages/image_add/设置.png"
            onTriggered:    mainWindow.showToolSelectDialog()
        }
        //GuidedActionRescue { }
    ]
}
