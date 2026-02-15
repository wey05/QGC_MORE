/****************************************************************************
 *
 * (c) 2009-2020 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/

#pragma once

#include <QThread>
#include <QTcpSocket>
#include <QGeoCoordinate>
#include <QUrl>
#include "Vehicle.h"
#include "Drivers/src/rtcm.h"
#include "RTCM/RTCMMavlink.h"
#include "QGCApplication.h"

class NTRIPSettings;

class NTRIPTCPLink : public QThread
{
    Q_OBJECT

public:
    NTRIPTCPLink(const QString& hostAddress,
                 int port,
                 const QString& username,
                 const QString& password,
                 const QString& mountpoint,
                 const QString& whitelist,
                 const bool&    enableVRS);
    ~NTRIPTCPLink();

signals:
    void error(const QString errorMsg);
    void RTCMDataUpdate(QByteArray message);

protected:
    void run() final;

private slots:
    void _readBytes();
    void _mavlinkMessageReceived            (LinkInterface* link, mavlink_message_t message);

private:
    enum class NTRIPState {
        uninitialised,
        waiting_for_http_response,
        waiting_for_rtcm_header,
        accumulating_rtcm_packet,
    };
 MAVLinkProtocol*    _mavlink = nullptr;
 int count=0;
 int flag=0;
    void _hardwareConnect(void);
    void _parse(const QByteArray &buffer);

    QTcpSocket*     _socket =   nullptr;

    QString         _hostAddress;
    int             _port;
    QString         _username;
    QString         _password;
    QString         _mountpoint;
    QSet<int>       _whitelist;
    bool            _isVRSEnable;

    // QUrl
    QUrl            _ntripURL;
    double lat = 32.32421;
    double lng = 118.321321;
    double alt = 21321;
    // Send NMEA
    void    _sendNMEA();
    void _updateposition(QGeoCoordinate coordinate);
 QGeoCoordinate _nmeaposition;
       Vehicle* _Vehicle= new Vehicle(MAV_AUTOPILOT_GENERIC, MAV_TYPE_GENERIC, qgcApp()->toolbox()->firmwarePluginManager());;
    QString _getCheckSum(QString line);

    // VRS Timer
    QTimer*          _vrsSendTimer;
    static const int _vrsSendRateMSecs = 300;

    RTCMParsing *_rtcm_parsing{nullptr};
    NTRIPState _state;

    QGCToolbox*  _toolbox = nullptr;
};

class NTRIP : public QGCTool {
    Q_OBJECT

public:
    NTRIP(QGCApplication* app, QGCToolbox* toolbox);

    // QGCTool overrides
    void setToolbox(QGCToolbox* toolbox) final;

public slots:
    void _tcpError          (const QString errorMsg);

private slots:

private:
    NTRIPTCPLink*                    _tcpLink = nullptr;
    RTCMMavlink*                     _rtcmMavlink = nullptr;


};
