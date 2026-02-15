/****************************************************************************
 *
 * (c) 2009-2020 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/

import QtQuick                  2.3
import QtQuick.Controls         1.2
import QtQuick.Dialogs          1.2
import QtPositioning            5.3

import QGroundControl               1.0
import QGroundControl.ScreenTools   1.0
import QGroundControl.Controls      1.0
import QGroundControl.Palette       1.0
import QGroundControl.Vehicle       1.0

Rectangle {
    id:         root
    width:      dataItem.width + _margin * 32
    height:     dataItem.height + _margin * 14
    color:      showPanel ? _bgColor : "transparent"
    radius:     10

    property bool showPanel:    true
    property var    _activeVehicle: QGroundControl.multiVehicleManager.activeVehicle

    property color  _bgColor:   Qt.rgba(0, 0, 0, 0)
    property real   _paramWidth:ScreenTools.defaultFontPixelWidth * 10
    property real   _bgHeight:  root.height * 0.86

    property real   _rollAngle:             _activeVehicle ? _activeVehicle.roll.rawValue : 0
    property real   _pitchAngle:            _activeVehicle ? _activeVehicle.pitch.rawValue : 0
    property real   _headingAngle:          _activeVehicle ? _activeVehicle.heading.rawValue : 0
    property real   _altitudeRelative:      _activeVehicle ? _activeVehicle.altitudeRelative.rawValue : 0
    property real   _altitudeAMSL:          _activeVehicle ? _activeVehicle.altitudeAMSL.rawValue : 0
    property real   _altitudeAll:           _activeVehicle ? _altitudeRelative + altitudeAMSL : 0

    property real   _groundSpeed:           _activeVehicle ? _activeVehicle.groundSpeed.rawValue : 0
    property real   _climbSpeed:            _activeVehicle ? _activeVehicle.climbRate.rawValue : 0
    property var    activeVehicleCoordinate:    _activeVehicle ? _activeVehicle.coordinate : QtPositioning.coordinate()

    property color  _valueColor:    "#FFFFFF"
    property color  _nameColor:     "#FFFFFF"
    property real   _valueWidth:    ScreenTools.defaultFontPixelWidth * 6
    property real   _nameWidth:     ScreenTools.defaultFontPixelWidth * 6
    property real   _margin:        ScreenTools.defaultFontPixelWidth / 2

    property real   _iconSize:      ScreenTools.defaultFontPixelHeight

    MouseArea {
        anchors.fill: parent
        onClicked: {

        }
    }

    //装饰性边框
        Image {
            id:         decorBorder
            width:      root.width
            source:     "/qmlimages/image_add/数据面板边框.png"
            mipmap:     true
            fillMode:   Image.PreserveAspectFit

            anchors.top: root.top
            anchors.left: root.left
            anchors.right: root.right
            anchors.leftMargin: _margin * 1
            anchors.rightMargin: _margin * 1
        }

    //我们需要展示的参数
    Item {
        id:         dataItem
        height:     _dataColumn.height
        width:      _dataColumn.width
        visible:    showPanel

        anchors.left:                   parent.left
        anchors.leftMargin:             _margin * 12
        anchors.verticalCenter:         parent.verticalCenter

        Column {
            id:         _dataColumn
            spacing:    _margin * 2

            //第一行三个参数：速度，高度，航程
            Row {
                spacing:    _margin * 15
                //参数1：速度
                Row {
                    spacing:    _margin * 2

                    Image {
                        id:         speedIcon
                        width:      _iconSize
                        height:     _iconSize
                        source:     "/qmlimages/image_add/速度.png"
                        mipmap:     true
                        fillMode:   Image.PreserveAspectFit
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    QGCLabel {
                        text:                       "速度"
                        font.bold:                  true
                        color:                      _nameColor
                        width:                      _nameWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }

                    QGCLabel {
                        font.bold:                  true
                        text:                       (_activeVehicle ? groundSpeed.toFixed(1) : "0.0") + "  m/s"
                        color:                      _valueColor
                        width:                      _valueWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }
                }

                //参数2：高度
                Row {
                    spacing:    _margin * 2

                    Image {
                        id:         altitudeRelativeIcon
                        width:      _iconSize
                        height:     _iconSize
                        source:     "/qmlimages/image_add/高度.png"
                        mipmap:     true
                        fillMode:   Image.PreserveAspectFit
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    QGCLabel {
                        text:                       "高度"
                        font.bold:                  true
                        color:                      _nameColor
                        width:                      _nameWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }

                    QGCLabel {
                        font.bold:                  true
                        text:                       _activeVehicle ? altitudeRelative.toFixed(1) + "  m" : "——/——"
                        color:                      _valueColor
                        width:                      _valueWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }
                }

                //参数3：航程
                Row {
                    spacing:    _margin * 2

                    Image {
                        id:         distanceIcon
                        width:      _iconSize
                        height:     _iconSize
                        source:     "/qmlimages/image_add/航程.png"
                        mipmap:     true
                        fillMode:   Image.PreserveAspectFit
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    QGCLabel {
                        text:                       "航程"
                        font.bold:                  true
                        color:                      _nameColor
                        width:                      _nameWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }

                    QGCLabel {
                        font.bold:                  true
                        text:                       "  " + (_activeVehicle ? (_activeVehicle.flightDistance.value / 1000.0).toFixed(3) : "0.000") + "  km"
                        color:                      _valueColor
                        width:                      _valueWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }
                }
            }

            //第二行三个参数：经度，纬度，GPS状态
            Row {
                spacing:    _margin * 15
                //参数4：经度
                Row {
                    spacing:    _margin * 2

                    Image {
                        id:         longitudeIcon
                        width:      _iconSize
                        height:     _iconSize
                        source:     "/qmlimages/image_add/经度.png"
                        mipmap:     true
                        fillMode:   Image.PreserveAspectFit
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    QGCLabel {
                        text:                       "经度"
                        font.bold:                  true
                        color:                      _nameColor
                        width:                      _nameWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }

                    QGCLabel {
                        font.bold:                  true
                        text:                       isNaN(activeVehicleCoordinate.longitude) ? "——/——" : activeVehicleCoordinate.longitude.toFixed(6)
                        color:                      _valueColor
                        width:                      _valueWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }
                }

                //参数5：纬度
                Row {
                    spacing:    _margin * 2

                    Image {
                        id:         latitudeIcon
                        width:      _iconSize
                        height:     _iconSize
                        source:     "/qmlimages/image_add/纬度.png"
                        mipmap:     true
                        fillMode:   Image.PreserveAspectFit
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    QGCLabel {
                        text:                       "纬度"
                        font.bold:                  true
                        color:                      _nameColor
                        width:                      _nameWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }

                    QGCLabel {
                        font.bold:                  true
                        text:                       isNaN(activeVehicleCoordinate.latitude) ? "——/——" : activeVehicleCoordinate.latitude.toFixed(6)
                        color:                      _valueColor
                        width:                      _valueWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }
                }

                //参数6：GPS状态
                Row {
                    spacing:    _margin * 2

                    Image {
                        id:         gpsIcon
                        width:      _iconSize
                        height:     _iconSize
                        source:     "/qmlimages/image_add/状态.png"
                        mipmap:     true
                        fillMode:   Image.PreserveAspectFit
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    QGCLabel {
                        text:                       "GPS状态"
                        font.bold:                  true
                        color:                      _nameColor
                        width:                      _nameWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }

                    QGCLabel {
                        font.bold:                  true
                        text:                       _activeVehicle ? _activeVehicle.gps.lock.enumStringValue : "【Not Found】"
                        color:                      _valueColor
                        width:                      _valueWidth
                        anchors.verticalCenter:     parent.verticalCenter
                    }
                }
            }
        }
    }

    //图标

}
