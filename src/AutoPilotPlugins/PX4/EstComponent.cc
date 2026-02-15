/****************************************************************************
 *
 * (c) 2009-2020 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/


/// @file
///     @brief  The Camera VehicleComponent is used to setup the camera modes and hardware
///             configuration to use it.
///     @author Gus Grubba <gus@auterion.com>

#include "EstComponent.h"
#include "PX4AutoPilotPlugin.h"

EstComponent::EstComponent(Vehicle* vehicle, AutoPilotPlugin* autopilot, QObject* parent) :
    VehicleComponent(vehicle, autopilot, parent),
    _name(tr("状态估计"))
{
}

QString EstComponent::name(void) const
{
    return _name;
}

QString EstComponent::description(void) const
{
    return tr("Camera setup is used to adjust camera and gimbal settings.");
}

QString EstComponent::iconResource(void) const
{
    return "/qmlimages/CameraComponentIcon.png";
}

bool EstComponent::requiresSetup(void) const
{
    return false;
}

bool EstComponent::setupComplete(void) const
{
    return true;
}

QStringList EstComponent::setupCompleteChangedTriggerList(void) const
{
    return QStringList();
}

QUrl EstComponent::setupSource(void) const
{
    return QUrl::fromUserInput("qrc:/qml/EstComponent.qml");
}

QUrl EstComponent::summaryQmlSource(void) const
{
    return QUrl::fromUserInput("qrc:/qml/EstComponentSummary.qml");
}
