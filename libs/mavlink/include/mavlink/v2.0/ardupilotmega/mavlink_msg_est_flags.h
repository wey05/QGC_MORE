#pragma once
// MESSAGE EST_FLAGS PACKING

#define MAVLINK_MSG_ID_EST_FLAGS 12922


typedef struct __mavlink_est_flags_t {
 uint8_t cs_gps; /*<   */
 uint8_t cs_opt_flow; /*<   */
 uint8_t cs_mag_hdg; /*<   */
 uint8_t cs_baro_hgt; /*<   */
 uint8_t cs_rng_hgt; /*<   */
 uint8_t cs_gps_hgt; /*<   */
 uint8_t cs_ev_pos; /*<   */
 uint8_t cs_ev_yaw; /*<   */
 uint8_t cs_ev_hgt; /*<   */
 uint8_t cs_gps_yaw; /*<   */
 uint8_t cs_ev_vel; /*<   */
} mavlink_est_flags_t;

#define MAVLINK_MSG_ID_EST_FLAGS_LEN 11
#define MAVLINK_MSG_ID_EST_FLAGS_MIN_LEN 11
#define MAVLINK_MSG_ID_12922_LEN 11
#define MAVLINK_MSG_ID_12922_MIN_LEN 11

#define MAVLINK_MSG_ID_EST_FLAGS_CRC 240
#define MAVLINK_MSG_ID_12922_CRC 240



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_EST_FLAGS { \
    12922, \
    "EST_FLAGS", \
    11, \
    {  { "cs_gps", NULL, MAVLINK_TYPE_UINT8_T, 0, 0, offsetof(mavlink_est_flags_t, cs_gps) }, \
         { "cs_opt_flow", NULL, MAVLINK_TYPE_UINT8_T, 0, 1, offsetof(mavlink_est_flags_t, cs_opt_flow) }, \
         { "cs_mag_hdg", NULL, MAVLINK_TYPE_UINT8_T, 0, 2, offsetof(mavlink_est_flags_t, cs_mag_hdg) }, \
         { "cs_baro_hgt", NULL, MAVLINK_TYPE_UINT8_T, 0, 3, offsetof(mavlink_est_flags_t, cs_baro_hgt) }, \
         { "cs_rng_hgt", NULL, MAVLINK_TYPE_UINT8_T, 0, 4, offsetof(mavlink_est_flags_t, cs_rng_hgt) }, \
         { "cs_gps_hgt", NULL, MAVLINK_TYPE_UINT8_T, 0, 5, offsetof(mavlink_est_flags_t, cs_gps_hgt) }, \
         { "cs_ev_pos", NULL, MAVLINK_TYPE_UINT8_T, 0, 6, offsetof(mavlink_est_flags_t, cs_ev_pos) }, \
         { "cs_ev_yaw", NULL, MAVLINK_TYPE_UINT8_T, 0, 7, offsetof(mavlink_est_flags_t, cs_ev_yaw) }, \
         { "cs_ev_hgt", NULL, MAVLINK_TYPE_UINT8_T, 0, 8, offsetof(mavlink_est_flags_t, cs_ev_hgt) }, \
         { "cs_gps_yaw", NULL, MAVLINK_TYPE_UINT8_T, 0, 9, offsetof(mavlink_est_flags_t, cs_gps_yaw) }, \
         { "cs_ev_vel", NULL, MAVLINK_TYPE_UINT8_T, 0, 10, offsetof(mavlink_est_flags_t, cs_ev_vel) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_EST_FLAGS { \
    "EST_FLAGS", \
    11, \
    {  { "cs_gps", NULL, MAVLINK_TYPE_UINT8_T, 0, 0, offsetof(mavlink_est_flags_t, cs_gps) }, \
         { "cs_opt_flow", NULL, MAVLINK_TYPE_UINT8_T, 0, 1, offsetof(mavlink_est_flags_t, cs_opt_flow) }, \
         { "cs_mag_hdg", NULL, MAVLINK_TYPE_UINT8_T, 0, 2, offsetof(mavlink_est_flags_t, cs_mag_hdg) }, \
         { "cs_baro_hgt", NULL, MAVLINK_TYPE_UINT8_T, 0, 3, offsetof(mavlink_est_flags_t, cs_baro_hgt) }, \
         { "cs_rng_hgt", NULL, MAVLINK_TYPE_UINT8_T, 0, 4, offsetof(mavlink_est_flags_t, cs_rng_hgt) }, \
         { "cs_gps_hgt", NULL, MAVLINK_TYPE_UINT8_T, 0, 5, offsetof(mavlink_est_flags_t, cs_gps_hgt) }, \
         { "cs_ev_pos", NULL, MAVLINK_TYPE_UINT8_T, 0, 6, offsetof(mavlink_est_flags_t, cs_ev_pos) }, \
         { "cs_ev_yaw", NULL, MAVLINK_TYPE_UINT8_T, 0, 7, offsetof(mavlink_est_flags_t, cs_ev_yaw) }, \
         { "cs_ev_hgt", NULL, MAVLINK_TYPE_UINT8_T, 0, 8, offsetof(mavlink_est_flags_t, cs_ev_hgt) }, \
         { "cs_gps_yaw", NULL, MAVLINK_TYPE_UINT8_T, 0, 9, offsetof(mavlink_est_flags_t, cs_gps_yaw) }, \
         { "cs_ev_vel", NULL, MAVLINK_TYPE_UINT8_T, 0, 10, offsetof(mavlink_est_flags_t, cs_ev_vel) }, \
         } \
}
#endif

/**
 * @brief Pack a est_flags message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param cs_gps   
 * @param cs_opt_flow   
 * @param cs_mag_hdg   
 * @param cs_baro_hgt   
 * @param cs_rng_hgt   
 * @param cs_gps_hgt   
 * @param cs_ev_pos   
 * @param cs_ev_yaw   
 * @param cs_ev_hgt   
 * @param cs_gps_yaw   
 * @param cs_ev_vel   
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_est_flags_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t cs_gps, uint8_t cs_opt_flow, uint8_t cs_mag_hdg, uint8_t cs_baro_hgt, uint8_t cs_rng_hgt, uint8_t cs_gps_hgt, uint8_t cs_ev_pos, uint8_t cs_ev_yaw, uint8_t cs_ev_hgt, uint8_t cs_gps_yaw, uint8_t cs_ev_vel)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_EST_FLAGS_LEN];
    _mav_put_uint8_t(buf, 0, cs_gps);
    _mav_put_uint8_t(buf, 1, cs_opt_flow);
    _mav_put_uint8_t(buf, 2, cs_mag_hdg);
    _mav_put_uint8_t(buf, 3, cs_baro_hgt);
    _mav_put_uint8_t(buf, 4, cs_rng_hgt);
    _mav_put_uint8_t(buf, 5, cs_gps_hgt);
    _mav_put_uint8_t(buf, 6, cs_ev_pos);
    _mav_put_uint8_t(buf, 7, cs_ev_yaw);
    _mav_put_uint8_t(buf, 8, cs_ev_hgt);
    _mav_put_uint8_t(buf, 9, cs_gps_yaw);
    _mav_put_uint8_t(buf, 10, cs_ev_vel);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_EST_FLAGS_LEN);
#else
    mavlink_est_flags_t packet;
    packet.cs_gps = cs_gps;
    packet.cs_opt_flow = cs_opt_flow;
    packet.cs_mag_hdg = cs_mag_hdg;
    packet.cs_baro_hgt = cs_baro_hgt;
    packet.cs_rng_hgt = cs_rng_hgt;
    packet.cs_gps_hgt = cs_gps_hgt;
    packet.cs_ev_pos = cs_ev_pos;
    packet.cs_ev_yaw = cs_ev_yaw;
    packet.cs_ev_hgt = cs_ev_hgt;
    packet.cs_gps_yaw = cs_gps_yaw;
    packet.cs_ev_vel = cs_ev_vel;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_EST_FLAGS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_EST_FLAGS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_EST_FLAGS_MIN_LEN, MAVLINK_MSG_ID_EST_FLAGS_LEN, MAVLINK_MSG_ID_EST_FLAGS_CRC);
}

/**
 * @brief Pack a est_flags message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param cs_gps   
 * @param cs_opt_flow   
 * @param cs_mag_hdg   
 * @param cs_baro_hgt   
 * @param cs_rng_hgt   
 * @param cs_gps_hgt   
 * @param cs_ev_pos   
 * @param cs_ev_yaw   
 * @param cs_ev_hgt   
 * @param cs_gps_yaw   
 * @param cs_ev_vel   
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_est_flags_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t cs_gps,uint8_t cs_opt_flow,uint8_t cs_mag_hdg,uint8_t cs_baro_hgt,uint8_t cs_rng_hgt,uint8_t cs_gps_hgt,uint8_t cs_ev_pos,uint8_t cs_ev_yaw,uint8_t cs_ev_hgt,uint8_t cs_gps_yaw,uint8_t cs_ev_vel)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_EST_FLAGS_LEN];
    _mav_put_uint8_t(buf, 0, cs_gps);
    _mav_put_uint8_t(buf, 1, cs_opt_flow);
    _mav_put_uint8_t(buf, 2, cs_mag_hdg);
    _mav_put_uint8_t(buf, 3, cs_baro_hgt);
    _mav_put_uint8_t(buf, 4, cs_rng_hgt);
    _mav_put_uint8_t(buf, 5, cs_gps_hgt);
    _mav_put_uint8_t(buf, 6, cs_ev_pos);
    _mav_put_uint8_t(buf, 7, cs_ev_yaw);
    _mav_put_uint8_t(buf, 8, cs_ev_hgt);
    _mav_put_uint8_t(buf, 9, cs_gps_yaw);
    _mav_put_uint8_t(buf, 10, cs_ev_vel);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_EST_FLAGS_LEN);
#else
    mavlink_est_flags_t packet;
    packet.cs_gps = cs_gps;
    packet.cs_opt_flow = cs_opt_flow;
    packet.cs_mag_hdg = cs_mag_hdg;
    packet.cs_baro_hgt = cs_baro_hgt;
    packet.cs_rng_hgt = cs_rng_hgt;
    packet.cs_gps_hgt = cs_gps_hgt;
    packet.cs_ev_pos = cs_ev_pos;
    packet.cs_ev_yaw = cs_ev_yaw;
    packet.cs_ev_hgt = cs_ev_hgt;
    packet.cs_gps_yaw = cs_gps_yaw;
    packet.cs_ev_vel = cs_ev_vel;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_EST_FLAGS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_EST_FLAGS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_EST_FLAGS_MIN_LEN, MAVLINK_MSG_ID_EST_FLAGS_LEN, MAVLINK_MSG_ID_EST_FLAGS_CRC);
}

/**
 * @brief Encode a est_flags struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param est_flags C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_est_flags_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_est_flags_t* est_flags)
{
    return mavlink_msg_est_flags_pack(system_id, component_id, msg, est_flags->cs_gps, est_flags->cs_opt_flow, est_flags->cs_mag_hdg, est_flags->cs_baro_hgt, est_flags->cs_rng_hgt, est_flags->cs_gps_hgt, est_flags->cs_ev_pos, est_flags->cs_ev_yaw, est_flags->cs_ev_hgt, est_flags->cs_gps_yaw, est_flags->cs_ev_vel);
}

/**
 * @brief Encode a est_flags struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param est_flags C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_est_flags_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_est_flags_t* est_flags)
{
    return mavlink_msg_est_flags_pack_chan(system_id, component_id, chan, msg, est_flags->cs_gps, est_flags->cs_opt_flow, est_flags->cs_mag_hdg, est_flags->cs_baro_hgt, est_flags->cs_rng_hgt, est_flags->cs_gps_hgt, est_flags->cs_ev_pos, est_flags->cs_ev_yaw, est_flags->cs_ev_hgt, est_flags->cs_gps_yaw, est_flags->cs_ev_vel);
}

/**
 * @brief Send a est_flags message
 * @param chan MAVLink channel to send the message
 *
 * @param cs_gps   
 * @param cs_opt_flow   
 * @param cs_mag_hdg   
 * @param cs_baro_hgt   
 * @param cs_rng_hgt   
 * @param cs_gps_hgt   
 * @param cs_ev_pos   
 * @param cs_ev_yaw   
 * @param cs_ev_hgt   
 * @param cs_gps_yaw   
 * @param cs_ev_vel   
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_est_flags_send(mavlink_channel_t chan, uint8_t cs_gps, uint8_t cs_opt_flow, uint8_t cs_mag_hdg, uint8_t cs_baro_hgt, uint8_t cs_rng_hgt, uint8_t cs_gps_hgt, uint8_t cs_ev_pos, uint8_t cs_ev_yaw, uint8_t cs_ev_hgt, uint8_t cs_gps_yaw, uint8_t cs_ev_vel)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_EST_FLAGS_LEN];
    _mav_put_uint8_t(buf, 0, cs_gps);
    _mav_put_uint8_t(buf, 1, cs_opt_flow);
    _mav_put_uint8_t(buf, 2, cs_mag_hdg);
    _mav_put_uint8_t(buf, 3, cs_baro_hgt);
    _mav_put_uint8_t(buf, 4, cs_rng_hgt);
    _mav_put_uint8_t(buf, 5, cs_gps_hgt);
    _mav_put_uint8_t(buf, 6, cs_ev_pos);
    _mav_put_uint8_t(buf, 7, cs_ev_yaw);
    _mav_put_uint8_t(buf, 8, cs_ev_hgt);
    _mav_put_uint8_t(buf, 9, cs_gps_yaw);
    _mav_put_uint8_t(buf, 10, cs_ev_vel);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_EST_FLAGS, buf, MAVLINK_MSG_ID_EST_FLAGS_MIN_LEN, MAVLINK_MSG_ID_EST_FLAGS_LEN, MAVLINK_MSG_ID_EST_FLAGS_CRC);
#else
    mavlink_est_flags_t packet;
    packet.cs_gps = cs_gps;
    packet.cs_opt_flow = cs_opt_flow;
    packet.cs_mag_hdg = cs_mag_hdg;
    packet.cs_baro_hgt = cs_baro_hgt;
    packet.cs_rng_hgt = cs_rng_hgt;
    packet.cs_gps_hgt = cs_gps_hgt;
    packet.cs_ev_pos = cs_ev_pos;
    packet.cs_ev_yaw = cs_ev_yaw;
    packet.cs_ev_hgt = cs_ev_hgt;
    packet.cs_gps_yaw = cs_gps_yaw;
    packet.cs_ev_vel = cs_ev_vel;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_EST_FLAGS, (const char *)&packet, MAVLINK_MSG_ID_EST_FLAGS_MIN_LEN, MAVLINK_MSG_ID_EST_FLAGS_LEN, MAVLINK_MSG_ID_EST_FLAGS_CRC);
#endif
}

/**
 * @brief Send a est_flags message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_est_flags_send_struct(mavlink_channel_t chan, const mavlink_est_flags_t* est_flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_est_flags_send(chan, est_flags->cs_gps, est_flags->cs_opt_flow, est_flags->cs_mag_hdg, est_flags->cs_baro_hgt, est_flags->cs_rng_hgt, est_flags->cs_gps_hgt, est_flags->cs_ev_pos, est_flags->cs_ev_yaw, est_flags->cs_ev_hgt, est_flags->cs_gps_yaw, est_flags->cs_ev_vel);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_EST_FLAGS, (const char *)est_flags, MAVLINK_MSG_ID_EST_FLAGS_MIN_LEN, MAVLINK_MSG_ID_EST_FLAGS_LEN, MAVLINK_MSG_ID_EST_FLAGS_CRC);
#endif
}

#if MAVLINK_MSG_ID_EST_FLAGS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_est_flags_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t cs_gps, uint8_t cs_opt_flow, uint8_t cs_mag_hdg, uint8_t cs_baro_hgt, uint8_t cs_rng_hgt, uint8_t cs_gps_hgt, uint8_t cs_ev_pos, uint8_t cs_ev_yaw, uint8_t cs_ev_hgt, uint8_t cs_gps_yaw, uint8_t cs_ev_vel)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint8_t(buf, 0, cs_gps);
    _mav_put_uint8_t(buf, 1, cs_opt_flow);
    _mav_put_uint8_t(buf, 2, cs_mag_hdg);
    _mav_put_uint8_t(buf, 3, cs_baro_hgt);
    _mav_put_uint8_t(buf, 4, cs_rng_hgt);
    _mav_put_uint8_t(buf, 5, cs_gps_hgt);
    _mav_put_uint8_t(buf, 6, cs_ev_pos);
    _mav_put_uint8_t(buf, 7, cs_ev_yaw);
    _mav_put_uint8_t(buf, 8, cs_ev_hgt);
    _mav_put_uint8_t(buf, 9, cs_gps_yaw);
    _mav_put_uint8_t(buf, 10, cs_ev_vel);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_EST_FLAGS, buf, MAVLINK_MSG_ID_EST_FLAGS_MIN_LEN, MAVLINK_MSG_ID_EST_FLAGS_LEN, MAVLINK_MSG_ID_EST_FLAGS_CRC);
#else
    mavlink_est_flags_t *packet = (mavlink_est_flags_t *)msgbuf;
    packet->cs_gps = cs_gps;
    packet->cs_opt_flow = cs_opt_flow;
    packet->cs_mag_hdg = cs_mag_hdg;
    packet->cs_baro_hgt = cs_baro_hgt;
    packet->cs_rng_hgt = cs_rng_hgt;
    packet->cs_gps_hgt = cs_gps_hgt;
    packet->cs_ev_pos = cs_ev_pos;
    packet->cs_ev_yaw = cs_ev_yaw;
    packet->cs_ev_hgt = cs_ev_hgt;
    packet->cs_gps_yaw = cs_gps_yaw;
    packet->cs_ev_vel = cs_ev_vel;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_EST_FLAGS, (const char *)packet, MAVLINK_MSG_ID_EST_FLAGS_MIN_LEN, MAVLINK_MSG_ID_EST_FLAGS_LEN, MAVLINK_MSG_ID_EST_FLAGS_CRC);
#endif
}
#endif

#endif

// MESSAGE EST_FLAGS UNPACKING


/**
 * @brief Get field cs_gps from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_gps(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  0);
}

/**
 * @brief Get field cs_opt_flow from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_opt_flow(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  1);
}

/**
 * @brief Get field cs_mag_hdg from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_mag_hdg(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  2);
}

/**
 * @brief Get field cs_baro_hgt from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_baro_hgt(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  3);
}

/**
 * @brief Get field cs_rng_hgt from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_rng_hgt(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  4);
}

/**
 * @brief Get field cs_gps_hgt from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_gps_hgt(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  5);
}

/**
 * @brief Get field cs_ev_pos from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_ev_pos(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  6);
}

/**
 * @brief Get field cs_ev_yaw from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_ev_yaw(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  7);
}

/**
 * @brief Get field cs_ev_hgt from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_ev_hgt(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  8);
}

/**
 * @brief Get field cs_gps_yaw from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_gps_yaw(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  9);
}

/**
 * @brief Get field cs_ev_vel from est_flags message
 *
 * @return   
 */
static inline uint8_t mavlink_msg_est_flags_get_cs_ev_vel(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  10);
}

/**
 * @brief Decode a est_flags message into a struct
 *
 * @param msg The message to decode
 * @param est_flags C-struct to decode the message contents into
 */
static inline void mavlink_msg_est_flags_decode(const mavlink_message_t* msg, mavlink_est_flags_t* est_flags)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    est_flags->cs_gps = mavlink_msg_est_flags_get_cs_gps(msg);
    est_flags->cs_opt_flow = mavlink_msg_est_flags_get_cs_opt_flow(msg);
    est_flags->cs_mag_hdg = mavlink_msg_est_flags_get_cs_mag_hdg(msg);
    est_flags->cs_baro_hgt = mavlink_msg_est_flags_get_cs_baro_hgt(msg);
    est_flags->cs_rng_hgt = mavlink_msg_est_flags_get_cs_rng_hgt(msg);
    est_flags->cs_gps_hgt = mavlink_msg_est_flags_get_cs_gps_hgt(msg);
    est_flags->cs_ev_pos = mavlink_msg_est_flags_get_cs_ev_pos(msg);
    est_flags->cs_ev_yaw = mavlink_msg_est_flags_get_cs_ev_yaw(msg);
    est_flags->cs_ev_hgt = mavlink_msg_est_flags_get_cs_ev_hgt(msg);
    est_flags->cs_gps_yaw = mavlink_msg_est_flags_get_cs_gps_yaw(msg);
    est_flags->cs_ev_vel = mavlink_msg_est_flags_get_cs_ev_vel(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_EST_FLAGS_LEN? msg->len : MAVLINK_MSG_ID_EST_FLAGS_LEN;
        memset(est_flags, 0, MAVLINK_MSG_ID_EST_FLAGS_LEN);
    memcpy(est_flags, _MAV_PAYLOAD(msg), len);
#endif
}
