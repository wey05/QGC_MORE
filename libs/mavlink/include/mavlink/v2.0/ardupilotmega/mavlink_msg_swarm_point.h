#pragma once
// MESSAGE SWARM_POINT PACKING

#define MAVLINK_MSG_ID_SWARM_POINT 12988


typedef struct __mavlink_swarm_point_t {
 float x; /*<  */
 float y; /*<  */
 float z; /*<  */
 float r; /*<  */
 float g; /*<  */
 float b; /*<  */
 uint16_t seq; /*<  */
} mavlink_swarm_point_t;

#define MAVLINK_MSG_ID_SWARM_POINT_LEN 26
#define MAVLINK_MSG_ID_SWARM_POINT_MIN_LEN 26
#define MAVLINK_MSG_ID_12988_LEN 26
#define MAVLINK_MSG_ID_12988_MIN_LEN 26

#define MAVLINK_MSG_ID_SWARM_POINT_CRC 6
#define MAVLINK_MSG_ID_12988_CRC 6



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_SWARM_POINT { \
    12988, \
    "SWARM_POINT", \
    7, \
    {  { "seq", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_swarm_point_t, seq) }, \
         { "x", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_swarm_point_t, x) }, \
         { "y", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_swarm_point_t, y) }, \
         { "z", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_swarm_point_t, z) }, \
         { "r", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_swarm_point_t, r) }, \
         { "g", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_swarm_point_t, g) }, \
         { "b", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_swarm_point_t, b) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_SWARM_POINT { \
    "SWARM_POINT", \
    7, \
    {  { "seq", NULL, MAVLINK_TYPE_UINT16_T, 0, 24, offsetof(mavlink_swarm_point_t, seq) }, \
         { "x", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_swarm_point_t, x) }, \
         { "y", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_swarm_point_t, y) }, \
         { "z", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_swarm_point_t, z) }, \
         { "r", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_swarm_point_t, r) }, \
         { "g", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_swarm_point_t, g) }, \
         { "b", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_swarm_point_t, b) }, \
         } \
}
#endif

/**
 * @brief Pack a swarm_point message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param seq  
 * @param x  
 * @param y  
 * @param z  
 * @param r  
 * @param g  
 * @param b  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_swarm_point_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint16_t seq, float x, float y, float z, float r, float g, float b)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_POINT_LEN];
    _mav_put_float(buf, 0, x);
    _mav_put_float(buf, 4, y);
    _mav_put_float(buf, 8, z);
    _mav_put_float(buf, 12, r);
    _mav_put_float(buf, 16, g);
    _mav_put_float(buf, 20, b);
    _mav_put_uint16_t(buf, 24, seq);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SWARM_POINT_LEN);
#else
    mavlink_swarm_point_t packet;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.r = r;
    packet.g = g;
    packet.b = b;
    packet.seq = seq;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SWARM_POINT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SWARM_POINT;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_SWARM_POINT_MIN_LEN, MAVLINK_MSG_ID_SWARM_POINT_LEN, MAVLINK_MSG_ID_SWARM_POINT_CRC);
}

/**
 * @brief Pack a swarm_point message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param seq  
 * @param x  
 * @param y  
 * @param z  
 * @param r  
 * @param g  
 * @param b  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_swarm_point_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint16_t seq,float x,float y,float z,float r,float g,float b)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_POINT_LEN];
    _mav_put_float(buf, 0, x);
    _mav_put_float(buf, 4, y);
    _mav_put_float(buf, 8, z);
    _mav_put_float(buf, 12, r);
    _mav_put_float(buf, 16, g);
    _mav_put_float(buf, 20, b);
    _mav_put_uint16_t(buf, 24, seq);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SWARM_POINT_LEN);
#else
    mavlink_swarm_point_t packet;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.r = r;
    packet.g = g;
    packet.b = b;
    packet.seq = seq;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SWARM_POINT_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SWARM_POINT;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_SWARM_POINT_MIN_LEN, MAVLINK_MSG_ID_SWARM_POINT_LEN, MAVLINK_MSG_ID_SWARM_POINT_CRC);
}

/**
 * @brief Encode a swarm_point struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param swarm_point C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_swarm_point_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_swarm_point_t* swarm_point)
{
    return mavlink_msg_swarm_point_pack(system_id, component_id, msg, swarm_point->seq, swarm_point->x, swarm_point->y, swarm_point->z, swarm_point->r, swarm_point->g, swarm_point->b);
}

/**
 * @brief Encode a swarm_point struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param swarm_point C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_swarm_point_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_swarm_point_t* swarm_point)
{
    return mavlink_msg_swarm_point_pack_chan(system_id, component_id, chan, msg, swarm_point->seq, swarm_point->x, swarm_point->y, swarm_point->z, swarm_point->r, swarm_point->g, swarm_point->b);
}

/**
 * @brief Send a swarm_point message
 * @param chan MAVLink channel to send the message
 *
 * @param seq  
 * @param x  
 * @param y  
 * @param z  
 * @param r  
 * @param g  
 * @param b  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_swarm_point_send(mavlink_channel_t chan, uint16_t seq, float x, float y, float z, float r, float g, float b)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_POINT_LEN];
    _mav_put_float(buf, 0, x);
    _mav_put_float(buf, 4, y);
    _mav_put_float(buf, 8, z);
    _mav_put_float(buf, 12, r);
    _mav_put_float(buf, 16, g);
    _mav_put_float(buf, 20, b);
    _mav_put_uint16_t(buf, 24, seq);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_POINT, buf, MAVLINK_MSG_ID_SWARM_POINT_MIN_LEN, MAVLINK_MSG_ID_SWARM_POINT_LEN, MAVLINK_MSG_ID_SWARM_POINT_CRC);
#else
    mavlink_swarm_point_t packet;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.r = r;
    packet.g = g;
    packet.b = b;
    packet.seq = seq;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_POINT, (const char *)&packet, MAVLINK_MSG_ID_SWARM_POINT_MIN_LEN, MAVLINK_MSG_ID_SWARM_POINT_LEN, MAVLINK_MSG_ID_SWARM_POINT_CRC);
#endif
}

/**
 * @brief Send a swarm_point message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_swarm_point_send_struct(mavlink_channel_t chan, const mavlink_swarm_point_t* swarm_point)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_swarm_point_send(chan, swarm_point->seq, swarm_point->x, swarm_point->y, swarm_point->z, swarm_point->r, swarm_point->g, swarm_point->b);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_POINT, (const char *)swarm_point, MAVLINK_MSG_ID_SWARM_POINT_MIN_LEN, MAVLINK_MSG_ID_SWARM_POINT_LEN, MAVLINK_MSG_ID_SWARM_POINT_CRC);
#endif
}

#if MAVLINK_MSG_ID_SWARM_POINT_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_swarm_point_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint16_t seq, float x, float y, float z, float r, float g, float b)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, x);
    _mav_put_float(buf, 4, y);
    _mav_put_float(buf, 8, z);
    _mav_put_float(buf, 12, r);
    _mav_put_float(buf, 16, g);
    _mav_put_float(buf, 20, b);
    _mav_put_uint16_t(buf, 24, seq);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_POINT, buf, MAVLINK_MSG_ID_SWARM_POINT_MIN_LEN, MAVLINK_MSG_ID_SWARM_POINT_LEN, MAVLINK_MSG_ID_SWARM_POINT_CRC);
#else
    mavlink_swarm_point_t *packet = (mavlink_swarm_point_t *)msgbuf;
    packet->x = x;
    packet->y = y;
    packet->z = z;
    packet->r = r;
    packet->g = g;
    packet->b = b;
    packet->seq = seq;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_POINT, (const char *)packet, MAVLINK_MSG_ID_SWARM_POINT_MIN_LEN, MAVLINK_MSG_ID_SWARM_POINT_LEN, MAVLINK_MSG_ID_SWARM_POINT_CRC);
#endif
}
#endif

#endif

// MESSAGE SWARM_POINT UNPACKING


/**
 * @brief Get field seq from swarm_point message
 *
 * @return  
 */
static inline uint16_t mavlink_msg_swarm_point_get_seq(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  24);
}

/**
 * @brief Get field x from swarm_point message
 *
 * @return  
 */
static inline float mavlink_msg_swarm_point_get_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field y from swarm_point message
 *
 * @return  
 */
static inline float mavlink_msg_swarm_point_get_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field z from swarm_point message
 *
 * @return  
 */
static inline float mavlink_msg_swarm_point_get_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field r from swarm_point message
 *
 * @return  
 */
static inline float mavlink_msg_swarm_point_get_r(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field g from swarm_point message
 *
 * @return  
 */
static inline float mavlink_msg_swarm_point_get_g(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field b from swarm_point message
 *
 * @return  
 */
static inline float mavlink_msg_swarm_point_get_b(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Decode a swarm_point message into a struct
 *
 * @param msg The message to decode
 * @param swarm_point C-struct to decode the message contents into
 */
static inline void mavlink_msg_swarm_point_decode(const mavlink_message_t* msg, mavlink_swarm_point_t* swarm_point)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    swarm_point->x = mavlink_msg_swarm_point_get_x(msg);
    swarm_point->y = mavlink_msg_swarm_point_get_y(msg);
    swarm_point->z = mavlink_msg_swarm_point_get_z(msg);
    swarm_point->r = mavlink_msg_swarm_point_get_r(msg);
    swarm_point->g = mavlink_msg_swarm_point_get_g(msg);
    swarm_point->b = mavlink_msg_swarm_point_get_b(msg);
    swarm_point->seq = mavlink_msg_swarm_point_get_seq(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_SWARM_POINT_LEN? msg->len : MAVLINK_MSG_ID_SWARM_POINT_LEN;
        memset(swarm_point, 0, MAVLINK_MSG_ID_SWARM_POINT_LEN);
    memcpy(swarm_point, _MAV_PAYLOAD(msg), len);
#endif
}
