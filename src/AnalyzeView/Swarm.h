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
#include <QList>
// Fordward decls
class Vehicle;
/// Controller for MavlinkConsole.qml.
class Swarm : public QStringListModel
{
    Q_OBJECT

public:
    Swarm();
    virtual ~Swarm();

    Q_INVOKABLE void sendCommand(QString command);
    Q_INVOKABLE void _sendcom(QString test1,QString test2,QString test3);
    Q_INVOKABLE QString historyUp(const QString& current);
    Q_INVOKABLE QString historyDown(const QString& current);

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

    Q_PROPERTY(float          test4       READ test4      NOTIFY valueChanged)
    float         test4           ()
    {
        return _test4;
    }

    Q_PROPERTY(QVector<float> x READ x NOTIFY valueChanged)
    QVector<float>         x           ()
    {
        return _x;
    }
    Q_PROPERTY(QVector<float> y READ y NOTIFY valueChanged)
    QVector<float>         y           ()
    {
        return _y;
    }
    Q_PROPERTY(QVector<float> z READ z NOTIFY valueChanged)
    QVector<float>         z           ()
    {
        return _z;
    }
    Q_PROPERTY(QVector<float> vx READ vx NOTIFY valueChanged)
    QVector<float>         vx           ()
    {
        return _vx;
    }
    Q_PROPERTY(QVector<float> vy READ vy NOTIFY valueChanged)
    QVector<float>         vy           ()
    {
        return _vy;
    }
    Q_PROPERTY(QVector<float> vz READ vz NOTIFY valueChanged)
    QVector<float>         vz           ()
    {
        return _vz;
    }

//    Q_PROPERTY(uav_pos_vel_local          uav1       READ uav1      NOTIFY valueChanged)
//    uav_pos_vel_local         uav1           ()
//    {
//        return _uav1;
//    }
private slots:
    void _setActiveVehicle  (Vehicle* vehicle);
    void _receiveData(uint8_t device, uint8_t flags, uint16_t timeout, uint32_t baudrate, QByteArray data);
    void _receiveMessage            (LinkInterface* link, mavlink_message_t message);
signals:
    void            valueChanged        ();
    void selectedChanged                ();

private:
    bool _processANSItext(QByteArray &line);
    void _sendSerialData(QByteArray, bool close = false);
    void writeLine(int line, const QByteArray &text);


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
    QString     _test1="dsada",_test2,_test3;
    float _test4=1.233f;
    QVector<float> _x,_y,_z,_vx,_vy,_vz;

    int           _cursor_home_pos;
    int           _cursor;
    QByteArray    _incoming_buffer;
    Vehicle*      _vehicle;
    QList<QMetaObject::Connection> _uas_connections;
    CommandHistory _history;

};

