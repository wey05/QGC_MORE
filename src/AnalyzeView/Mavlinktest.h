#pragma once

#include "MAVLinkProtocol.h"
#include "Vehicle.h"
#include "QmlObjectListModel.h"
#include "Fact.h"
#include "FactMetaData.h"
#include <QObject>
#include <QString>
#include <QMetaObject>
#include <QStringListModel>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
//#include "src/qgcunittest/UnitTest.h"
//#include "MockLink.h"
#include "MissionManager.h"
#include "src/qgcunittest/MultiSignalSpy.h"
//#include "MissionControllerManagerTest.h"
#include "PlanMasterController.h"
#include "MissionController.h"
#include "SimpleMissionItem.h"
#include <QTimer>
// Fordward decls
class Vehicle;

/// Controller for MavlinkConsole.qml.
class Mavlinktest : public QStringListModel
{
    Q_OBJECT

public:
    Mavlinktest();
    virtual ~Mavlinktest();

    Q_INVOKABLE void sendCommand(QString command);
    Q_INVOKABLE void _sendcom(QString test1,QString test2,QString test3);
    Q_INVOKABLE void read_piont(const QString& filename);
    //Q_INVOKABLE void loadFromFile(const QString& filename);
    Q_INVOKABLE void send_piont();
     Q_INVOKABLE void update_status();
    Q_INVOKABLE void start_swarm();
    Q_INVOKABLE void set_gps_origin(QString lat,QString lon,QString alt);
    Q_INVOKABLE QString historyUp(const QString& current);
    Q_INVOKABLE QString historyDown(const QString& current);
    Q_INVOKABLE void start_timer();
    Q_INVOKABLE void change_position();
     Q_INVOKABLE void change_rtl();
      Q_INVOKABLE void send_start_time(QString time);


    Q_PROPERTY(QString          test1       READ test1      NOTIFY valueChanged)
    QString         test1           ()
    {
        return _test1;
    }

    Q_PROPERTY(QString          test2       READ test2      NOTIFY valueChanged)
    QString         test2           ()
    {
        return _test2;
    }

    Q_PROPERTY(QString          test3       READ test3      NOTIFY valueChanged)
    QString         test3           ()
    {
        return _test3;
    }
    Q_PROPERTY(QString          dist       READ dist      NOTIFY valueChanged)
    QString         dist           ()
    {
        return _dist;
    }
    Q_PROPERTY(QString          posxy       READ posxy      NOTIFY valueChanged)
    QString         posxy           ()
    {
        return _posxy;
    }
    Q_PROPERTY(QString          posz       READ posz      NOTIFY valueChanged)
    QString         posz           ()
    {
        return _posz;
    }
    Q_PROPERTY(QString          yaw       READ yaw      NOTIFY valueChanged)
    QString         yaw           ()
    {
        return _yaw;
    }
    Q_PROPERTY(QString         points_sended       READ points_sended      NOTIFY valueChanged)
    QString         points_sended           ()
    {
        return _points_sended;
    }
    Q_PROPERTY(QString         points_recived       READ points_recived      NOTIFY valueChanged)
    QString         points_recived           ()
    {
        return _points_recived;
    }
    Q_PROPERTY(QString         points_readed       READ points_readed      NOTIFY valueChanged)
    QString         points_readed           ()
    {
        return _points_readed;
    }
    Q_PROPERTY(QString         uav_sended       READ uav_sended      NOTIFY valueChanged)
    QString         uav_sended           ()
    {
        return _uav_sended;
    }
    Q_PROPERTY(QString         uavnum       READ uavnum      NOTIFY valueChanged)
    QString         uavnum           ()
    {
        return _uavnum;
    }
    Q_PROPERTY(QString         uav_seq       READ uav_seq      NOTIFY valueChanged)
    QString         uav_seq           ()
    {
        return _uav_seq;
    }
    Q_PROPERTY(QString         uav_recived       READ uav_recived      NOTIFY valueChanged)
    QString         uav_recived           ()
    {
        return _uav_recived;
    }
    Q_PROPERTY(QVector<float> Latitude READ Latitude NOTIFY valueChanged)
    QVector<float>         Latitude           ()
    {
        return _latitude;
    }
    Q_PROPERTY(QVector<float> Longitude READ Longitude NOTIFY valueChanged)
    QVector<float>         Longitude           ()
    {
        return _longitude;
    }
    Q_PROPERTY(QVector<float> Altitude READ Altitude NOTIFY valueChanged)
    QVector<float>         Altitude           ()
    {
        return _altitude;
    }
    Q_PROPERTY(QString uav_count READ uav_count NOTIFY valueChanged)
    QString         uav_count           ()
    {
        return _uav_count;
    }
    Q_PROPERTY(QString uav_count1 READ uav_count1 NOTIFY valueChanged)
    QString         uav_count1           ()
    {
        return _uav_count1;
    }
    Q_PROPERTY(QString dandian READ dandian NOTIFY valueChanged)
    QString         dandian           ()
    {
        return _dandian;
    }
    Q_PROPERTY(QString guding READ guding NOTIFY valueChanged)
    QString         guding           ()
    {
        return _guding;
    }
    Q_PROPERTY(QString fudian READ fudian NOTIFY valueChanged)
    QString         fudian           ()
    {
        return _fudian;
    }
    Q_PROPERTY(QString weidingwei READ weidingwei NOTIFY valueChanged)
    QString         weidingwei           ()
    {
        return _weidingwei;
    }
    Q_PROPERTY(QString ready_count READ ready_count NOTIFY valueChanged)
    QString         ready_count           ()
    {
        return _ready_count;
    }
    Q_PROPERTY(QString point_readed_count READ point_readed_count NOTIFY valueChanged)
    QString         point_readed_count           ()
    {
        return _point_readed_count;
    }
    Q_PROPERTY(QString pos_mode_count READ pos_mode_count NOTIFY valueChanged)
    QString         pos_mode_count           ()
    {
        return _pos_mode_count;
    }
    Q_PROPERTY(QString ctl_mode_count READ ctl_mode_count NOTIFY valueChanged)
    QString         ctl_mode_count           ()
    {
        return _ctl_mode_count;
    }
    Q_PROPERTY(QString start_swarm_time_readed READ start_swarm_time_readed NOTIFY valueChanged)
    QString         start_swarm_time_readed           ()
    {
        return _start_swarm_time_readed;
    }

private slots:
    void _setActiveVehicle  (Vehicle* vehicle);
    void _receiveData(uint8_t device, uint8_t flags, uint16_t timeout, uint32_t baudrate, QByteArray data);
    void _receiveMessage            (LinkInterface* link, mavlink_message_t message);
   // void _recive_ack();
signals:
    void            valueChanged        ();
    void selectedChanged                ();

private:
    bool _processANSItext(QByteArray &line);
    void _sendSerialData(QByteArray, bool close = false);
    void writeLine(int line, const QByteArray &text);
    void showmessage();
    void LocalToGeodetic(float local_x, float local_y, float local_z, float& latitude, float& longitude, float& altitude);
    struct ObjectData {
        int frame;
        std::string objectName;
        float x, y, z;
        float r, g, b;
    };
    QTimer timer,timer_status;
    QVector<float> _latitude,_longitude,_altitude;
    QVector<int8_t> point_readed,start_time_readed;
    int check_process(int n);
    int flag=0;
    int count=0;
    int curr_uav=0,curr_count=0;
    class CommandHistory
    {
    public:
        void append(const QString& command);
        QString up(const QString& current);
        QString down(const QString& current);
    private:
        static constexpr int maxHistoryLength = 100;
        QList<QString> _history;
        int _index = 0;
    };
    QString     _test1,_test2,_test3,_dist,_posxy,_posz,_yaw,_uav_count,_uav_count1,_point_readed_count,_pos_mode_count,_ctl_mode_count,_start_swarm_time_readed;
    int __uav_count=0;
    QString _points_sended,_points_recived,_points_readed,_uav_seq,_uav_recived,_uavnum,_uav_sended;
    QString _dandian,_guding,_fudian,_weidingwei,_ready_count;
    int points_send,points_recive,points_read;
    uint16_t seq=0,curr_seq=0;
    uint16_t ack;
    uint16_t unused;
    uint64_t gps_time;
    int           _cursor_home_pos;
    int           _cursor;
    QByteArray    _incoming_buffer;
    Vehicle*      _vehicle;
    QList<QMetaObject::Connection> _uas_connections;
    CommandHistory _history;
      std::vector<ObjectData> objectDataList;
      QmlObjectListModel* _vehiclelist;
      float origin_latitude ,origin_longitude ,origin_altitude ;
      int swarm_time;
      MissionController*      _missionController          = nullptr;
      enum PX4_CUSTOM_MAIN_MODE {
          PX4_CUSTOM_MAIN_MODE_MANUAL = 1,
          PX4_CUSTOM_MAIN_MODE_ALTCTL,
          PX4_CUSTOM_MAIN_MODE_POSCTL,
          PX4_CUSTOM_MAIN_MODE_AUTO,
          PX4_CUSTOM_MAIN_MODE_ACRO,
          PX4_CUSTOM_MAIN_MODE_OFFBOARD,
          PX4_CUSTOM_MAIN_MODE_STABILIZED,
          PX4_CUSTOM_MAIN_MODE_RATTITUDE,
          PX4_CUSTOM_MAIN_MODE_SIMPLE /* unused, but reserved for future use */
      };
      enum PX4_CUSTOM_SUB_MODE_AUTO {
          PX4_CUSTOM_SUB_MODE_AUTO_READY = 1,
          PX4_CUSTOM_SUB_MODE_AUTO_TAKEOFF,
          PX4_CUSTOM_SUB_MODE_AUTO_LOITER,
          PX4_CUSTOM_SUB_MODE_AUTO_MISSION,
          PX4_CUSTOM_SUB_MODE_AUTO_RTL,
          PX4_CUSTOM_SUB_MODE_AUTO_LAND,
          PX4_CUSTOM_SUB_MODE_AUTO_RTGS,
          PX4_CUSTOM_SUB_MODE_AUTO_FOLLOW_TARGET,
          PX4_CUSTOM_SUB_MODE_AUTO_PRECLAND
      };

};

