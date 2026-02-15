/****************************************************************************
 *
 * (c) 2009-2020 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/

import QtQuick          2.3
import QtQuick.Layouts  1.11

import QGroundControl               1.0
import QGroundControl.Controls      1.0
import QGroundControl.Palette       1.0
import QGroundControl.ScreenTools   1.0

Rectangle {
    color:          qgcPal.window
    anchors.fill:   parent

    readonly property real _margins: ScreenTools.defaultFontPixelHeight

    QGCPalette { id: qgcPal; colorGroupEnabled: true }

    QGCFlickable {
        anchors.margins:    _margins
        anchors.fill:       parent
        contentWidth:       grid.width
        contentHeight:      grid.height
        clip:               true

        GridLayout {
            id:         grid
            columns:    2

            QGCLabel { text: qsTr("超维空间科技淘宝店铺（超高性价比，强力技术支持）") }
            QGCLabel {
                linkColor:          qgcPal.text
                text:               "<a href=\"https://shop458667071.m.taobao.com\">https://shop458667071.m.taobao.com</a>"
                onLinkActivated:    Qt.openUrlExternally(link)
            }

            QGCLabel { text: qsTr("超维空间科技bilibili (保姆级ROS PX4教程)") }
            QGCLabel {
                linkColor:          qgcPal.text
                text:               "<a href=\"https://space.bilibili.com/479817593/video\">https://space.bilibili.com/479817593/video</a>"
                onLinkActivated:    Qt.openUrlExternally(link)
            }

            QGCLabel { text: qsTr("超维空间科技CSDN博客 （ROS PX4一站式学习）") }
            QGCLabel {
                linkColor:          qgcPal.text
                text:               "<a href=\"https://blog.csdn.net/qq_38768959?type=blog\">https://blog.csdn.net/qq_38768959?type=blog</a>"
                onLinkActivated:    Qt.openUrlExternally(link)
            }
            QGCLabel { text: qsTr("QQ交流群") }
            QGCLabel {
                linkColor:          qgcPal.text
                text:               "<a >723098715</a>"
                onLinkActivated:    Qt.openUrlExternally(link)
            }
        }
    }
}
