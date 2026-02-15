#pragma once
// MESSAGE SWARM_STATUS PACKING

#define MAVLINK_MSG_ID_SWARM_STATUS 12990


typedef struct __mavlink_swarm_status_t {
 float state5; /*<  */
 int16_t state3; /*<  */
 int16_t state4; /*<  */
 int8_t state1; /*<  */
 int8_t state2; /*<  */
} mavlink_swarm_status_t;

#define MAVLINK_MSG_ID_SWARM_STATUS_LEN 10
#define MAVLINK_MSG_ID_SWARM_STATUS_MIN_LEN 10
#define MAVLINK_MSG_ID_12990_LEN 10
#define MAVLINK_MSG_ID_12990_MIN_LEN 10

#define MAVLINK_MSG_ID_SWARM_STATUS_CRC 88
#define MAVLINK_MSG_ID_12990_CRC 88



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_SWARM_STATUS { \
    12990, \
    "SWARM_STATUS", \
    5, \
    {  { "state1", NULL, MAVLINK_TYPE_INT8_T, 0, 8, offsetof(mavlink_swarm_status_t, state1) }, \
         { "state2", NULL, MAVLINK_TYPE_INT8_T, 0, 9, offsetof(mavlink_swarm_status_t, state2) }, \
         { "state3", NULL, MAVLINK_TYPE_INT16_T, 0, 4, offsetof(mavlink_swarm_status_t, state3) }, \
         { "state4", NULL, MAVLINK_TYPE_INT16_T, 0, 6, offsetof(mavlink_swarm_status_t, state4) }, \
         { "state5", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_swarm_status_t, state5) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_SWARM_STATUS { \
    "SWARM_STATUS", \
    5, \
    {  { "state1", NULL, MAVLINK_TYPE_INT8_T, 0, 8, offsetof(mavlink_swarm_status_t, state1) }, \
         { "state2", NULL, MAVLINK_TYPE_INT8_T, 0, 9, offsetof(mavlink_swarm_status_t, state2) }, \
         { "state3", NULL, MAVLINK_TYPE_INT16_T, 0, 4, offsetof(mavlink_swarm_status_t, state3) }, \
         { "state4", NULL, MAVLINK_TYPE_INT16_T, 0, 6, offsetof(mavlink_swarm_status_t, state4) }, \
         { "state5", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_swarm_status_t, state5) }, \
         } \
}
#endif

/**
 * @brief Pack a swarm_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param state1  
 * @param state2  
 * @param state3  
 * @param state4  
 * @param state5  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_swarm_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               int8_t state1, int8_t state2, int16_t state3, int16_t state4, float state5)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_STATUS_LEN];
    _mav_put_float(buf, 0, state5);
    _mav_put_int16_t(buf, 4, state3);
    _mav_put_int16_t(buf, 6, state4);
    _mav_put_int8_t(buf, 8, state1);
    _mav_put_int8_t(buf, 9, state2);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SWARM_STATUS_LEN);
#else
    mavlink_swarm_status_t packet;
    packet.state5 = state5;
    packet.state3 = state3;
    packet.state4 = state4;
    packet.state1 = state1;
    packet.state2 = state2;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SWARM_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SWARM_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_SWARM_STATUS_MIN_LEN, MAVLINK_MSG_ID_SWARM_STATUS_LEN, MAVLINK_MSG_ID_SWARM_STATUS_CRC);
}

/**
 * @brief Pack a swarm_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param state1  
 * @param state2  
 * @param state3  
 * @param state4  
 * @param state5  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_swarm_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   int8_t state1,int8_t state2,int16_t state3,int16_t state4,float state5)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_STATUS_LEN];
    _mav_put_float(buf, 0, state5);
    _mav_put_int16_t(buf, 4, state3);
    _mav_put_int16_t(buf, 6, state4);
    _mav_put_int8_t(buf, 8, state1);
    _mav_put_int8_t(buf, 9, state2);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SWARM_STATUS_LEN);
#else
    mavlink_swarm_status_t packet;
    packet.state5 = state5;
    packet.state3 = state3;
    packet.state4 = state4;
    packet.state1 = state1;
    packet.state2 = state2;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SWARM_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SWARM_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_SWARM_STATUS_MIN_LEN, MAVLINK_MSG_ID_SWARM_STATUS_LEN, MAVLINK_MSG_ID_SWARM_STATUS_CRC);
}

/**
 * @brief Encode a swarm_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param swarm_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_swarm_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_swarm_status_t* swarm_status)
{
    return mavlink_msg_swarm_status_pack(system_id, component_id, msg, swarm_status->state1, swarm_status->state2, swarm_status->state3, swarm_status->state4, swarm_status->state5);
}

/**
 * @brief Encode a swarm_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param swarm_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_swarm_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_swarm_status_t* swarm_status)
{
    return mavlink_msg_swarm_status_pack_chan(system_id, component_id, chan, msg, swarm_status->state1, swarm_status->state2, swarm_status->state3, swarm_status->state4, swarm_status->state5);
}

/**
 * @brief Send a swarm_status message
 * @param chan MAVLink channel to send the message
 *
 * @param state1  
 * @param state2  
 * @param state3  
 * @param state4  
 * @param state5  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_swarm_status_send(mavlink_channel_t chan, int8_t state1, int8_t state2, int16_t state3, int16_t state4, float state5)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_STATUS_LEN];
    _mav_put_float(buf, 0, state5);
    _mav_put_int16_t(buf, 4, state3);
    _mav_put_int16_t(buf, 6, state4);
    _mav_put_int8_t(buf, 8, state1);
    _mav_put_int8_t(buf, 9, state2);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_STATUS, buf, MAVLINK_MSG_ID_SWARM_STATUS_MIN_LEN, MAVLINK_MSG_ID_SWARM_STATUS_LEN, MAVLINK_MSG_ID_SWARM_STATUS_CRC);
#else
    mavlink_swarm_status_t packet;
    packet.state5 = state5;
    packet.state3 = state3;
    packet.state4 = state4;
    packet.state1 = state1;
    packet.state2 = state2;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_STATUS, (const char *)&packet, MAVLINK_MSG_ID_SWARM_STATUS_MIN_LEN, MAVLINK_MSG_ID_SWARM_STATUS_LEN, MAVLINK_MSG_ID_SWARM_STATUS_CRC);
#endif
}

/**
 * @brief Send a swarm_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_swarm_status_send_struct(mavlink_channel_t chan, const mavlink_swarm_status_t* swarm_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_swarm_status_send(chan, swarm_status->state1, swarm_status->state2, swarm_status->state3, swarm_status->state4, swarm_status->state5);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_STATUS, (const char *)swarm_status, MAVLINK_MSG_ID_SWARM_STATUS_MIN_LEN, MAVLINK_MSG_ID_SWARM_STATUS_LEN, MAVLINK_MSG_ID_SWARM_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_SWARM_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_swarm_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  int8_t state1, int8_t state2, int16_t state3, int16_t state4, float state5)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, state5);
    _mav_put_int16_t(buf, 4, state3);
    _mav_put_int16_t(buf, 6, state4);
    _mav_put_int8_t(buf, 8, state1);
    _mav_put_int8_t(buf, 9, state2);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_STATUS, buf, MAVLINK_MSG_ID_SWARM_STATUS_MIN_LEN, MAVLINK_MSG_ID_SWARM_STATUS_LEN, MAVLINK_MSG_ID_SWARM_STATUS_CRC);
#else
    mavlink_swarm_status_t *packet = (mavlink_swarm_status_t *)msgbuf;
    packet->state5 = state5;
    packet->state3 = state3;
    packet->state4 = state4;
    packet->state1 = state1;
    packet->state2 = state2;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_STATUS, (const char *)packet, MAVLINK_MSG_ID_SWARM_STATUS_MIN_LEN, MAVLINK_MSG_ID_SWARM_STATUS_LEN, MAVLINK_MSG_ID_SWARM_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE SWARM_STATUS UNPACKING


/**
 * @brief Get field state1 from swarm_status message
 *
 * @return  
 */
static inline int8_t mavlink_msg_swarm_status_get_state1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int8_t(msg,  8);
}

/**
 * @brief Get field state2 from swarm_status message
 *
 * @return  
 */
static inline int8_t mavlink_msg_swarm_status_get_state2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int8_t(msg,  9);
}

/**
 * @brief Get field state3 from swarm_status message
 *
 * @return  
 */
static inline int16_t mavlink_msg_swarm_status_get_state3(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  4);
}

/**
 * @brief Get field state4 from swarm_status message
 *
 * @return  
 */
static inline int16_t mavlink_msg_swarm_status_get_state4(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  6);
}

/**
 * @brief Get field state5 from swarm_status message
 *
 * @return  
 */
static inline float mavlink_msg_swarm_status_get_state5(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Decode a swarm_status message into a struct
 *
 * @param msg The message to decode
 * @param swarm_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_swarm_status_decode(const mavlink_message_t* msg, mavlink_swarm_status_t* swarm_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    swarm_status->state5 = mavlink_msg_swarm_status_get_state5(msg);
    swarm_status->state3 = mavlink_msg_swarm_status_get_state3(msg);
    swarm_status->state4 = mavlink_msg_swarm_status_get_state4(msg);
    swarm_status->state1 = mavlink_msg_swarm_status_get_state1(msg);
    swarm_status->state2 = mavlink_msg_swarm_status_get_state2(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_SWARM_STATUS_LEN? msg->len : MAVLINK_MSG_ID_SWARM_STATUS_LEN;
        memset(swarm_status, 0, MAVLINK_MSG_ID_SWARM_STATUS_LEN);
    memcpy(swarm_status, _MAV_PAYLOAD(msg), len);
#endif
}
