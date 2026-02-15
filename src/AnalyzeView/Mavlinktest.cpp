#include "Mavlinktest.h"
#include "QGCApplication.h"
#include "UAS.h"
#include "MAVLinkInspectorController.h"
#include "MultiVehicleManager.h"
#include <QtCharts/QLineSeries>
Mavlinktest::Mavlinktest()
    : QStringListModel(),
      _cursor_home_pos{-1},
      _cursor{0},
      _vehicle{nullptr}
{
    auto *manager = qgcApp()->toolbox()->multiVehicleManager();
    connect(manager, &MultiVehicleManager::activeVehicleChanged, this, &Mavlinktest::_setActiveVehicle);
    _setActiveVehicle(manager->activeVehicle());
    MAVLinkProtocol* mavlinkProtocol = qgcApp()->toolbox()->mavlinkProtocol();
    connect(mavlinkProtocol, &MAVLinkProtocol::messageReceived, this, &Mavlinktest::_receiveMessage);
    connect(&timer, &QTimer::timeout, this, &Mavlinktest::send_piont);
    connect(&timer_status, &QTimer::timeout, this, &Mavlinktest::update_status);
    timer.setInterval(500);
timer_status.setInterval(500);
timer_status.start();
    _latitude.resize(2500);
    _longitude.resize(2500);
    _altitude.resize(2500);
    point_readed.resize(10);
    start_time_readed.resize(10);
}

Mavlinktest::~Mavlinktest()
{
    if (_vehicle)
    {
        QByteArray msg;
        _sendSerialData(msg, true);
    }
}

void
Mavlinktest::read_piont(const QString& filename)
{
  //  string  pointfile=filename.toStdString();
    std::ifstream csvFile(filename.toStdString());
//    QFileInfo fileInfo(filename);
//    QFile file(filename);
    if (!csvFile.is_open()) {
        std::cout << "Failed to open CSV file." << std::endl;

    }

    std::string line;
    std::getline(csvFile, line);  // Skip header
    int i=0;
    while (std::getline(csvFile, line)) {
        std::istringstream iss(line);
        ObjectData data;

        char comma;
        iss >> data.frame >> comma;
        std::getline(iss, data.objectName, ',');
        iss >> data.x >> comma >> data.y >> comma >> data.z >> comma;
        iss >> data.r >> comma >> data.g >> comma >> data.b;

        objectDataList.push_back(data);
        float latitude,longitude,altitude;
        LocalToGeodetic(data.x, data.y, data.z, latitude, longitude, altitude);
        _latitude.replace(i,latitude);
        _longitude.replace(i,longitude);
        _altitude.replace(i,altitude);
//        std::cout <<_latitude[i]<<std::endl;
       i++;
        _points_readed=QString::number(i);
        emit valueChanged();
    }


    // Print out read data
    for (const auto& data : objectDataList) {
        size_t prefixPos = data.objectName.find("UAV_");
        if (prefixPos != std::string::npos) {
            // 如果找到了 "UAV_"，则从该位置后面提取子字符串
            std::string extractedNumberStr = data.objectName.substr(prefixPos + 4);

            // 将提取的子字符串转换为整数
            int extractedNumber = std::stoi(extractedNumberStr);

            std::cout << "提取的数字: " << extractedNumber << std::endl;
        } else {
            std::cout << "未找到前缀" << std::endl;
        }
        std::cout << "Frame: " << data.frame << " Object: " << data.objectName
                  << " Position: (" << data.x << ", " << data.y << ", " << data.z
                  << ") Color: (" << data.r << ", " << data.g << ", " << data.b << ")" << std::endl;
        _uavnum=QString::fromStdString(data.objectName);
        emit valueChanged();
    }
}

void Mavlinktest::
LocalToGeodetic(float local_x, float local_y, float local_z, float& latitude, float& longitude, float& altitude) {
    float earth_radius = 6371000.0f;

    float lat_diff = (local_y / earth_radius) * (180.0f / M_PI);
    float lon_diff = (local_x / (earth_radius * cosf(origin_latitude * M_PI / 180.0f))) * (180.0f / M_PI);
    float alt_diff = local_z;

    latitude = origin_latitude + lat_diff;
    longitude = origin_longitude + lon_diff;
    altitude = origin_altitude - alt_diff;
}
void
Mavlinktest::start_timer()
{
    timer.start();
}

void
Mavlinktest::send_start_time(QString time)
{
    swarm_time=time.toInt();
    qDebug()<<"swarm_time"<<swarm_time;

    if (!_vehicle)
    {
        qWarning() << "Internal error";
        return;
    }
    auto *manager = qgcApp()->toolbox()->multiVehicleManager();
    _vehiclelist=manager->vehicles();
    if(_vehiclelist && _vehiclelist->objectList()->count()>0)
    {
        for(int i=0;i<_vehiclelist->objectList()->count();i++)
        {
            QObject* obj =  _vehiclelist->get(i);
            Vehicle* vehicle0=static_cast<Vehicle*> (obj);
            if (vehicle0) {
                WeakLinkInterfacePtr weakLink = _vehicle->vehicleLinkManager()->primaryLink();
                if (!weakLink.expired()) {
                    SharedLinkInterfacePtr sharedLink = weakLink.lock();

                    if (!sharedLink) {
                        qCDebug(VehicleLog) << "_handlePing: primary link gone!";
                        return;
                    }
                    //            auto protocol = qgcApp()->toolbox()->mavlinkProtocol();
                    auto priority_link =sharedLink;
                    mavlink_message_t msg;
                    //gps_time
                    mavlink_msg_swarm_start_time_pack_chan(vehicle0->id(),
                                                           0,
                                                           priority_link->mavlinkChannel(),
                                                           &msg,
                                                               gps_time+swarm_time*1000000);

//                    mavlink_msg_swarm_point_pack_chan(_vehicle->id(),
//                                                      251,
//                                                      priority_link->mavlinkChannel(),
//                                                      &msg,
//                                                      0,
//                                                      0,
//                                                      0,
//                                                      0,
//                                                      0,
//                                                      0,
//                                                      0);

                    _vehicle->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);
                    //  qDebug()<<"start swarm";


                }
            }
        }
    }

}
void
Mavlinktest::update_status()
{
    auto *manager = qgcApp()->toolbox()->multiVehicleManager();
    _vehiclelist=manager->vehicles();
    __uav_count=0;

    if(_vehiclelist && _vehiclelist->objectList()->count()>0)
    {
        int q=0,w=0,e=0,r=0,ready=0,point_read_count=0,pos_count=0,rtl_count=0,start_swarm_time=0;
    for(int i=0;i<_vehiclelist->objectList()->count();i++)
    {
        QObject* obj =  _vehiclelist->get(i);
        Vehicle* vehicle0=static_cast<Vehicle*> (obj);
//        if(_vehiclelist && _vehiclelist->objectList()->count()==1)
//        {
//            vehicle0->parameterManager()->refreshAllParameters();
//        }
        if (!vehicle0->vehicleLinkManager()->communicationLost()) {
            __uav_count++;
            //.gps.lock.enumStringValue
            if((vehicle0->baseMode()==81)&&(vehicle0->customMode()==196608))
            {
                pos_count++;
            }
            if((vehicle0->baseMode()==29)&&(vehicle0->customMode()==84148224))
            {
                rtl_count++;
            }

//            qDebug()<<"mode"<<vehicle0->baseMode();
//            qDebug()<<"mode1"<<vehicle0->customMode();
            if(vehicle0->getFact("gps.lock")->enumIndex()<=1)
            {
                q++;
            }
             if(vehicle0->getFact("gps.lock")->enumIndex()>1&&vehicle0->getFact("gps.lock")->enumIndex()<=4)
            {
                w++;
            }
             if(vehicle0->getFact("gps.lock")->enumIndex()==5)
            {
                e++;
            }
             if(vehicle0->getFact("gps.lock")->enumIndex()==6)
            {
                r++;
            }
             if(vehicle0->readyToFly())
            {
                ready++;
            }

        }
        if(point_readed[vehicle0->id()-1]==1)
        {
            point_read_count++;
        }
        if(start_time_readed[vehicle0->id()-1]==1)
        {
            start_swarm_time++;
        }


//        for(int i=0;i<10;i++)
//        {
//            qDebug()<<"point_readed[vehicle0->id()-1]"<<i<<point_readed[i];
//        }
//        qDebug()<<"vehicle0->id()"<<vehicle0->id()<<"point_readed[vehicle0->id()-1]"<<point_readed[vehicle0->id()-1];
        _weidingwei=QString::number(q);
        _dandian=QString::number(w);
        _fudian=QString::number(e);
        _guding=QString::number(r);
        _ready_count=QString::number(ready);

        emit valueChanged();
        }
    _pos_mode_count=QString::number(pos_count);
        _ctl_mode_count=QString::number(rtl_count);
        _point_readed_count=QString::number(point_read_count);
        _start_swarm_time_readed=QString::number(start_swarm_time);
       // qDebug()<<"point_read_count"<<point_read_count;
        emit valueChanged();
    }

_uav_count=QString::number(__uav_count);
    _uav_count1=QString::number(_vehiclelist->objectList()->count());
    emit valueChanged();
}

void
Mavlinktest::send_piont()
{

  // qDebug()<<"timer";
    if (!_vehicle)
    {
        qWarning() << "Internal error";
        return;
    }
    if(origin_longitude>-0.1&&origin_longitude<0.1)
    {
        qWarning() << "no gps orin";
        return;
    }
    auto *manager = qgcApp()->toolbox()->multiVehicleManager();
     _vehiclelist=manager->vehicles();

    if(_vehiclelist && _vehiclelist->objectList()->count()>0)
    {
        if(curr_count<_vehiclelist->objectList()->count())
       //     qDebug()<<"count"<<_vehiclelist->objectList()->count();
//        for(int i=0;i<_vehiclelist->objectList()->count();i++)
        {
            QObject* obj =  _vehiclelist->get(curr_count);
            Vehicle* vehicle0=static_cast<Vehicle*> (obj);
            if (vehicle0) {
    WeakLinkInterfacePtr weakLink = vehicle0->vehicleLinkManager()->primaryLink();
    if (!weakLink.expired()) {
        SharedLinkInterfacePtr sharedLink = weakLink.lock();

        if (!sharedLink) {
            qCDebug(VehicleLog) << "_handlePing: primary link gone!";
            return;
        }
        //            auto protocol = qgcApp()->toolbox()->mavlinkProtocol();
        auto priority_link =sharedLink;
        mavlink_message_t msg;
        _uav_seq=QString::number(vehicle0->id());
                emit valueChanged();
                if(curr_seq<250)
                {

                if(seq==curr_seq)
                {
//            curr_seq++;
//                }
//                else
//                {
//            _points_sended=QString::number(curr_seq);
//            emit valueChanged();
            mavlink_msg_swarm_point_pack_chan(vehicle0->id(),
                                              vehicle0->id(),
                                              priority_link->mavlinkChannel(),
                                              &msg,
                                              curr_seq,
                                             _latitude[curr_seq*10+vehicle0->id()-1],
                                              _longitude[curr_seq*10+vehicle0->id()-1],
                                              _altitude[curr_seq*10+vehicle0->id()-1],
                                              0,
                                              0,
                                              0);
         //   qDebug()<<"send";

            vehicle0->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);

                }
                curr_seq=seq;
                }
                else
                {
                seq=0;
            curr_seq=0;
            curr_count++;
                }
                _uav_sended=QString::number(curr_count);;
emit valueChanged();
             //   qDebug()<<"curr_seq"<<curr_seq<<"curr_count"<<curr_count<<"ack"<<ack<<"seq"<<seq<<"vehicle0->id()"<<vehicle0->id();

    }
            }
        }
    }

}
void
Mavlinktest::start_swarm()
{
    if (!_vehicle)
    {
        qWarning() << "Internal error";
        return;
    }
    auto *manager = qgcApp()->toolbox()->multiVehicleManager();
    _vehiclelist=manager->vehicles();
    if(_vehiclelist && _vehiclelist->objectList()->count()>0)
    {
        for(int i=0;i<_vehiclelist->objectList()->count();i++)
        {
            QObject* obj =  _vehiclelist->get(i);
            Vehicle* vehicle0=static_cast<Vehicle*> (obj);
            if (vehicle0) {
    WeakLinkInterfacePtr weakLink = _vehicle->vehicleLinkManager()->primaryLink();
    if (!weakLink.expired()) {
        SharedLinkInterfacePtr sharedLink = weakLink.lock();

        if (!sharedLink) {
            qCDebug(VehicleLog) << "_handlePing: primary link gone!";
            return;
        }
        //            auto protocol = qgcApp()->toolbox()->mavlinkProtocol();
        auto priority_link =sharedLink;
        mavlink_message_t msg;

            mavlink_msg_swarm_point_pack_chan(_vehicle->id(),
                                              251,
                                              priority_link->mavlinkChannel(),
                                              &msg,
                                              0,
                                              0,
                                              0,
                                              0,
                                              0,
                                              0,
                                              0);

            _vehicle->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);
          //  qDebug()<<"start swarm";


    }
            }
        }
    }
}

void
Mavlinktest::change_position()
{
    if (!_vehicle)
    {
        qWarning() << "Internal error";
        return;
    }
    auto *manager = qgcApp()->toolbox()->multiVehicleManager();
    _vehiclelist=manager->vehicles();
    if(_vehiclelist && _vehiclelist->objectList()->count()>0)
    {
        for(int i=0;i<_vehiclelist->objectList()->count();i++)
        {
            QObject* obj =  _vehiclelist->get(i);
            Vehicle* vehicle0=static_cast<Vehicle*> (obj);
            if (vehicle0) {
    WeakLinkInterfacePtr weakLink = _vehicle->vehicleLinkManager()->primaryLink();
    if (!weakLink.expired()) {
            SharedLinkInterfacePtr sharedLink = weakLink.lock();

            if (!sharedLink) {
            qCDebug(VehicleLog) << "_handlePing: primary link gone!";
            return;
            }
            //            auto protocol = qgcApp()->toolbox()->mavlinkProtocol();
            auto priority_link =sharedLink;
            mavlink_message_t msg;

                                mavlink_msg_command_long_pack_chan(vehicle0->id(),
                                                                   0,
                                                                   priority_link->mavlinkChannel(),
                                                                   &msg,
                                                                   vehicle0->id(),
                                                                   0,
                                                                   MAV_CMD_DO_SET_MODE,
                                                                   0.0f,
                                                                   1,
                                                                   PX4_CUSTOM_MAIN_MODE_POSCTL,
                                                                   NAN,
                                                                   NAN,
                                                                   NAN,
                                                                   NAN,
                                                                   NAN);

            _vehicle->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);
            qDebug()<<"change position";


    }
            }
        }
    }
}

void
Mavlinktest::change_rtl()
{
    if (!_vehicle)
    {
        qWarning() << "Internal error";
        return;
    }
    auto *manager = qgcApp()->toolbox()->multiVehicleManager();
    _vehiclelist=manager->vehicles();
    if(_vehiclelist && _vehiclelist->objectList()->count()>0)
    {
        for(int i=0;i<_vehiclelist->objectList()->count();i++)
        {
            QObject* obj =  _vehiclelist->get(i);
            Vehicle* vehicle0=static_cast<Vehicle*> (obj);
            if (vehicle0) {
    WeakLinkInterfacePtr weakLink = _vehicle->vehicleLinkManager()->primaryLink();
    if (!weakLink.expired()) {
            SharedLinkInterfacePtr sharedLink = weakLink.lock();

            if (!sharedLink) {
            qCDebug(VehicleLog) << "_handlePing: primary link gone!";
            return;
            }
            //            auto protocol = qgcApp()->toolbox()->mavlinkProtocol();
            auto priority_link =sharedLink;
            mavlink_message_t msg;

            mavlink_msg_command_long_pack_chan(vehicle0->id(),
                                               0,
                                               priority_link->mavlinkChannel(),
                                               &msg,
                                               vehicle0->id(),
                                               0,
                                               MAV_CMD_DO_SET_MODE,
                                               0.0f,
                                               1,
                                               PX4_CUSTOM_MAIN_MODE_AUTO,
                                               PX4_CUSTOM_SUB_MODE_AUTO_RTL,
                                               NAN,
                                               NAN,
                                               NAN,
                                               NAN);

            _vehicle->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);
            qDebug()<<"change rtl";


    }
            }
        }
    }
}



void
Mavlinktest::set_gps_origin(QString lat,QString lon,QString alt)
{
 origin_latitude=lat.toFloat();
 origin_longitude=lon.toFloat();
 origin_altitude=alt.toFloat();
 qDebug()<<"GPS origin seted";
            }

void
Mavlinktest::sendCommand(QString command)
{
    _history.append(command);
    command.append("\n");
    _sendSerialData(qPrintable(command));
    _cursor_home_pos = -1;
    _cursor = rowCount();
}

QString
Mavlinktest::historyUp(const QString& current)
{
    return _history.up(current);
}

QString
Mavlinktest::historyDown(const QString& current)
{
    return _history.down(current);
}

void
Mavlinktest::_setActiveVehicle(Vehicle* vehicle)
{
    for (auto &con : _uas_connections)
    {
        disconnect(con);
    }
    _uas_connections.clear();

    _vehicle = vehicle;

    if (_vehicle)
    {
        _incoming_buffer.clear();
        // Reset the model
        setStringList(QStringList());
        _cursor = 0;
        _cursor_home_pos = -1;
        _uas_connections << connect(_vehicle, &Vehicle::mavlinkSerialControl, this, &Mavlinktest::_receiveData);
    }
}

void
Mavlinktest::_receiveData(uint8_t device, uint8_t, uint16_t, uint32_t, QByteArray data)
{
    if (device != SERIAL_CONTROL_DEV_SHELL)
    {
        return;
    }
 //   auto idx = index(_cursor);
//setData(idx,  QString("%1 ttyS6 -> * [%2]").arg(QTime::currentTime().toString("HH:mm:ss.zzz")).arg(12));


    // Append incoming data and parse for ANSI codes
    _incoming_buffer.append(data);
    while(!_incoming_buffer.isEmpty())
    {
        bool newline = false;
        int idx = _incoming_buffer.indexOf('\n');
        if (idx == -1)
        {
            // Read the whole incoming buffer
            idx = _incoming_buffer.size();
        }
        else
        {
            newline = true;
        }

        QByteArray fragment = _incoming_buffer.mid(0, idx);
        if (_processANSItext(fragment))
        {
            writeLine(_cursor, fragment);
            if (newline)
            {
                _cursor++;
            }
            _incoming_buffer.remove(0, idx + (newline ? 1 : 0));
        }
        else
        {
            // ANSI processing failed, need more data
            return;
        }
    }
}

void
Mavlinktest::showmessage()
{
    qgcApp()->showAppMessage(tr("需要救援，请尽快启动救生圈"));
}
int Mavlinktest::check_process(int n)
{
    int num[4];
    num[0] = n / 1000;//千数
    num[1] = n / 100 % 10;//百数
    num[2] = n / 10 % 10;//十数
    num[3] = n % 10;//个位
    for(int i = 0;i < 4;i++)
    {
        num[i] = (num[i] + 9) % 10;//加9，然后除以10 取余
    }
    //第1 位和第3 位上的数字互换，第2 位和第4 位上的数字互换
    int check_value = num[0] * 10  + num[1];
    return check_value;

}
void
Mavlinktest::_receiveMessage(LinkInterface*, mavlink_message_t message)
{
 mavlink_test_mavlink_t mavlink_test;
    mavlink_distance_sensor_t mavlink_dist;
 if(message.msgid==MAVLINK_MSG_ID_GPS_RAW_INT)
 {
        //qDebug()<<"receive MAVLINK_MSG_ID_TEST_MAVLINK";
        mavlink_gps_raw_int_t gps_raw;
        mavlink_msg_gps_raw_int_decode(&message,&gps_raw);
        gps_time=gps_raw.time_usec;
qDebug()<<"gps_time"<<gps_raw.time_usec;
        //        qDebug()<<_test1<<_test2<<_test3;
        //        qDebug()<<"从模式"<<heartbeat.custom_mode;
 }
    if(message.msgid==MAVLINK_MSG_ID_TEST_MAVLINK)
    {
        //qDebug()<<"receive MAVLINK_MSG_ID_TEST_MAVLINK";


        mavlink_msg_test_mavlink_decode(&message, &mavlink_test);

//id=pwm.base_mode;
//_name=QString::number(heartbeat.base_mode);
        _test1=QString::number(mavlink_test.test1);
        _test2=QString::number(mavlink_test.test2);
        _test3=QString::number(mavlink_test.test3);
        emit valueChanged();
//        qDebug()<<_test1<<_test2<<_test3;
//        qDebug()<<"从模式"<<heartbeat.custom_mode;
    }
    if(message.msgid==MAVLINK_MSG_ID_SWARM_REQ_ACK)
    {
        mavlink_swarm_req_ack_t swarm_req_ack;
        mavlink_msg_swarm_req_ack_decode(&message, &swarm_req_ack);
        seq=swarm_req_ack.seq;
        ack=swarm_req_ack.ack;
        _uav_recived=QString::number(swarm_req_ack.ack);
        emit valueChanged();

        if (!_vehicle)
        {
            qWarning() << "Internal error";
            return;
        }
        if(origin_longitude>-0.1&&origin_longitude<0.1)
        {
            qWarning() << "no gps orin1";
            return;
        }
        auto *manager = qgcApp()->toolbox()->multiVehicleManager();
        _vehiclelist=manager->vehicles();

        if(_vehiclelist && _vehiclelist->objectList()->count()>0)
        {

            for(int i=0;i<_vehiclelist->objectList()->count();i++)
            {
                QObject* obj =  _vehiclelist->get(i);
                Vehicle* vehicle0=static_cast<Vehicle*> (obj);
                if (vehicle0->id()==ack)
                {
            WeakLinkInterfacePtr weakLink = vehicle0->vehicleLinkManager()->primaryLink();
            if (!weakLink.expired()) {
            SharedLinkInterfacePtr sharedLink = weakLink.lock();

            if (!sharedLink) {
            qCDebug(VehicleLog) << "_handlePing: primary link gone!";
            return;
            }
            //            auto protocol = qgcApp()->toolbox()->mavlinkProtocol();
            auto priority_link =sharedLink;
            mavlink_message_t msg;
            _uav_seq=QString::number(vehicle0->id());
            emit valueChanged();
            if(seq<250)
            {
            mavlink_msg_swarm_point_pack_chan(vehicle0->id(),
                                              vehicle0->id(),
                                              priority_link->mavlinkChannel(),
                                              &msg,
                                              seq,
                                              _latitude[seq*10+vehicle0->id()-1],
                                              _longitude[seq*10+vehicle0->id()-1],
                                              _altitude[seq*10+vehicle0->id()-1],
                                              0,
                                              0,
                                              0);
            qDebug()<<"send1"<<"seq"<<seq;
            _points_sended=QString::number(seq);;
            emit valueChanged();
            vehicle0->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);
                }
            }
            }
            }



    }
    }

    if(message.msgid==MAVLINK_MSG_ID_SWARM_STATUS)
    {
    mavlink_swarm_status_t swarm_status;
    mavlink_msg_swarm_status_decode(&message, &swarm_status);
    point_readed.replace(message.sysid-1,swarm_status.state1);
    start_time_readed.replace(message.sysid-1,swarm_status.state2);
  //  qDebug()<<"sysid"<<message.sysid<<"state1"<<swarm_status.state1;
    }

    if(message.msgid==MAVLINK_MSG_ID_DISTANCE_SENSOR)
    {
      //  qDebug()<<"receive MAVLINK_MSG_ID_TEST_MAVLINK";


        mavlink_msg_distance_sensor_decode(&message, &mavlink_dist);

        //id=pwm.base_mode;
        //_name=QString::number(heartbeat.base_mode);
        _dist=QString::number(mavlink_dist.current_distance);
        emit valueChanged();
//        qDebug()<<_dist;
        //        qDebug()<<"从模式"<<heartbeat.custom_mode;
    }
    mavlink_adsb_vehicle_t _mavlink_adsb_vehicle;
     if(message.msgid==MAVLINK_MSG_ID_ADSB_VEHICLE)
    {
        mavlink_msg_adsb_vehicle_decode(&message,&_mavlink_adsb_vehicle);
        if(_mavlink_adsb_vehicle.hor_velocity>12344.9&&_mavlink_adsb_vehicle.hor_velocity<12345.1&&flag==0)
        {
            flag++;
            _vehicle->_say(tr("需要救援"));
            showmessage();
        }
    }
     mavlink_est_flags_t _mavlink_est_flags;
     if(message.msgid==MAVLINK_MSG_ID_EST_FLAGS)
    {
        mavlink_msg_est_flags_decode(&message,&_mavlink_est_flags);
        if(_mavlink_est_flags.cs_baro_hgt||_mavlink_est_flags.cs_ev_hgt||_mavlink_est_flags.cs_gps_hgt||_mavlink_est_flags.cs_rng_hgt)
        {
        if(_mavlink_est_flags.cs_baro_hgt)
        {
            _posz=QString::fromLocal8Bit("气压计");
        }
        if(_mavlink_est_flags.cs_ev_hgt)
        {
            _posz=QString::fromLocal8Bit("视觉");
        }
        if(_mavlink_est_flags.cs_gps_hgt)
        {
            _posz="GPS";
        }
        if(_mavlink_est_flags.cs_rng_hgt)
        {
            _posz=QString::fromLocal8Bit("测距仪");
        }
        }
        else
        {
        _posz=QString::fromLocal8Bit("无数据");
        }
        if(_mavlink_est_flags.cs_ev_pos||_mavlink_est_flags.cs_gps||_mavlink_est_flags.cs_opt_flow)
        {
        if(_mavlink_est_flags.cs_ev_pos)
        {
            _posxy=QString::fromLocal8Bit("视觉");
        }
        if(_mavlink_est_flags.cs_gps)
        {
            _posxy="GPS";
        }
        if(_mavlink_est_flags.cs_opt_flow)
        {
            _posxy=QString::fromLocal8Bit("光流");
        }
        }
        else
        {
        _posxy=QString::fromLocal8Bit("无数据");
        }
        if(_mavlink_est_flags.cs_ev_yaw||_mavlink_est_flags.cs_gps_yaw||_mavlink_est_flags.cs_mag_hdg)
        {
        if(_mavlink_est_flags.cs_ev_yaw)
        {
            _yaw=QString::fromLocal8Bit("视觉");
        }
        if(_mavlink_est_flags.cs_gps_yaw)
        {
            _yaw="GPS";
        }
        if(_mavlink_est_flags.cs_mag_hdg)
        {
            _yaw=QString::fromLocal8Bit("磁罗盘");
        }
        }
        else
        {
        _yaw=QString::fromLocal8Bit("无数据");
        }
 emit valueChanged();
    }
     mavlink_gcs_check_t _mavlink_gcs_check;
     if(message.msgid==MAVLINK_MSG_ID_GCS_CHECK)
     {
 count++;
// qDebug()<<count;
 if(count>50)
 {
        count=50;
 }
 if(count>5&&count<50)
 {
mavlink_msg_gcs_check_decode(&message,&_mavlink_gcs_check);
 _mavlink_gcs_check.rx=check_process(_mavlink_gcs_check.tx);
//qDebug()<<"_mavlink_gcs_check.rx"<<_mavlink_gcs_check.rx;
WeakLinkInterfacePtr weakLink = _vehicle->vehicleLinkManager()->primaryLink();
if (!weakLink.expired()) {
        SharedLinkInterfacePtr sharedLink = weakLink.lock();

        if (!sharedLink) {
            qCDebug(VehicleLog) << "_handlePing: primary link gone!";
            return;
        }
        //   auto protocol = qgcApp()->toolbox()->mavlinkProtocol();
        auto priority_link =sharedLink;

mavlink_message_t msg;
mavlink_msg_gcs_check_pack_chan(_vehicle->id(),1,  priority_link->mavlinkChannel(),
                                &msg,
                                     0,_mavlink_gcs_check.rx,0);

      _vehicle->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);
    }
 }
}
//    if(mavlink_test.test1==0&&mavlink_test.test2==12345&&flag==0&&mavlink_test.test3>0.9&&mavlink_test.test3<1.1)
//    {
//        flag++;
//            _vehicle->_say(tr("需要救援"));
//        showmessage();
//    }
}


void Mavlinktest::_sendcom(QString test1,QString test2,QString test3)
{
//_vehicle->_say(tr("警告"));
//_say(tr("warning"));
    if (!_vehicle)
    {
        qWarning() << "Internal error";
        return;
    }
//    _vehicle->sendCommand(1,209,true,1,0,66,3,0,2,0);
_vehicle->motorTest(5,66,100,true);
    WeakLinkInterfacePtr weakLink = _vehicle->vehicleLinkManager()->primaryLink();
    if (!weakLink.expired()) {
        SharedLinkInterfacePtr sharedLink = weakLink.lock();

        if (!sharedLink) {
            qCDebug(VehicleLog) << "_handlePing: primary link gone!";
            return;
        }
         //   auto protocol = qgcApp()->toolbox()->mavlinkProtocol();
            auto priority_link =sharedLink;

            uint8_t send_test1=test1.toUInt();
            int16_t send_test2=test2.toShort();
            float send_test3=test3.toFloat();
            mavlink_message_t msg;
//            mavlink_msg_test_mavlink_pack_chan(_vehicle->id(),
//                                               1,
//                                               priority_link->mavlinkChannel(),
//                                               &msg,
//                                               send_test1,
//                                               send_test2,
//                                               send_test3);
//           _vehicle->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);
            qDebug()<<"send"<<send_test1<<send_test2<<send_test3;
            if(send_test1==1&&send_test2==2)
            {
            _vehicle->_say(tr("救生圈正在启动"));
           mavlink_msg_gps_raw_int_pack_chan(_vehicle->id(),
                1,
                priority_link->mavlinkChannel(),
                &msg,
                123456,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0,
                                             0
                                              );
            _vehicle->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);
        }
    }

}
void
Mavlinktest::_sendSerialData(QByteArray data, bool close)
{
    if (!_vehicle)
    {
        qWarning() << "Internal error";
        return;
    }

    WeakLinkInterfacePtr weakLink = _vehicle->vehicleLinkManager()->primaryLink();
    if (!weakLink.expired()) {
        SharedLinkInterfacePtr sharedLink = weakLink.lock();

        if (!sharedLink) {
            qCDebug(VehicleLog) << "_handlePing: primary link gone!";
            return;
        }


        // Send maximum sized chunks until the complete buffer is transmitted
        while(data.size())
        {
            QByteArray chunk{data.left(MAVLINK_MSG_SERIAL_CONTROL_FIELD_DATA_LEN)};
            //uint8_t flags = SERIAL_CONTROL_FLAG_EXCLUSIVE |  SERIAL_CONTROL_FLAG_RESPOND | SERIAL_CONTROL_FLAG_MULTI;
            if (close)
            {
             //   flags = 0;
            }
           // auto protocol = qgcApp()->toolbox()->mavlinkProtocol();
            auto priority_link =sharedLink;
            mavlink_message_t msg{};



//            mavlink_msg_serial_control_pack_chan(
//                protocol->getSystemId(),
//                protocol->getComponentId(),
//                priority_link->mavlinkChannel(),
//                &msg,
//                SERIAL_CONTROL_DEV_SHELL,
//                flags,
//                0,
//                0,
//                chunk.size(),
//                reinterpret_cast<uint8_t*>(chunk.data()));
            _vehicle->sendMessageOnLinkThreadSafe(sharedLink.get(), msg);
            data.remove(0, chunk.size());
        }
    }




}

bool
Mavlinktest::_processANSItext(QByteArray &line)
{
    // Iterate over the incoming buffer to parse off known ANSI control codes
    for (int i = 0; i < line.size(); i++)
    {
        if (line.at(i) == '\x1B')
        {
            // For ANSI codes we expect at least 3 incoming chars
            if (i < line.size() - 2 && line.at(i+1) == '[')
            {
                // Parse ANSI code
                switch(line.at(i+2))
                {
                    default:
                        continue;
                    case 'H':
                        if (_cursor_home_pos == -1)
                        {
                            // Assign new home position if home is unset
                            _cursor_home_pos = _cursor;
                        }
                        else
                        {
                            // Rewind write cursor position to home
                            _cursor = _cursor_home_pos;
                        }
                        break;
                    case 'K':
                        // Erase the current line to the end
                        if (_cursor < rowCount())
                        {
                            setData(index(_cursor), "");
                        }
                        break;
                    case '2':
                        // Check for sufficient buffer size
                        if ( i >= line.size() - 3)
                        {
                            return false;
                        }

                        if (line.at(i+3) == 'J' && _cursor_home_pos != -1)
                        {
                            // Erase everything and rewind to home
                            bool blocked = blockSignals(true);
                            for (int j = _cursor_home_pos; j < rowCount(); j++)
                            {
                                setData(index(j), "");
                            }
                            blockSignals(blocked);
                            QVector<int> roles;
                            roles.reserve(2);
                            roles.append(Qt::DisplayRole);
                            roles.append(Qt::EditRole);
                            emit dataChanged(index(_cursor), index(rowCount()), roles);
                        }
                        // Even if we didn't understand this ANSI code, remove the 4th char
                        line.remove(i+3,1);
                        break;
                }
                // Remove the parsed ANSI code and decrement the bufferpos
                line.remove(i, 3);
                i--;
            }
            else
            {
                // We can reasonably expect a control code was fragemented
                // Stop parsing here and wait for it to come in
                return false;
            }
        }
    }
    return true;
}

void
Mavlinktest::writeLine(int line, const QByteArray &text)
{
    auto rc = rowCount();
    if (line >= rc)
    {
        insertRows(rc, 1 + line - rc);
    }
    auto idx = index(line);
    setData(idx, data(idx, Qt::DisplayRole).toString() + text);
}

void Mavlinktest::CommandHistory::append(const QString& command)
{
    if (command.length() > 0)
    {

        // do not append duplicates
        if (_history.length() == 0 || _history.last() != command)
        {

            if (_history.length() >= maxHistoryLength)
            {
                _history.removeFirst();
            }
            _history.append(command);
        }
    }
    _index = _history.length();
}

QString Mavlinktest::CommandHistory::up(const QString& current)
{
    if (_index <= 0)
    {
        return current;
    }

    --_index;
    if (_index < _history.length())
    {
        return _history[_index];
    }
    return "";
}

QString Mavlinktest::CommandHistory::down(const QString& current)
{
    if (_index >= _history.length())
    {
        return current;
    }

    ++_index;
    if (_index < _history.length())
    {
        return _history[_index];
    }
    return "";
}

