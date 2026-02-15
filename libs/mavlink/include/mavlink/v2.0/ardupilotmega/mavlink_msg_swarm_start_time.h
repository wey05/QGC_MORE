#pragma once
// MESSAGE SWARM_START_TIME PACKING

#define MAVLINK_MSG_ID_SWARM_START_TIME 12991


typedef struct __mavlink_swarm_start_time_t {
 uint64_t swarm_start_time; /*<  */
} mavlink_swarm_start_time_t;

#define MAVLINK_MSG_ID_SWARM_START_TIME_LEN 8
#define MAVLINK_MSG_ID_SWARM_START_TIME_MIN_LEN 8
#define MAVLINK_MSG_ID_12991_LEN 8
#define MAVLINK_MSG_ID_12991_MIN_LEN 8

#define MAVLINK_MSG_ID_SWARM_START_TIME_CRC 172
#define MAVLINK_MSG_ID_12991_CRC 172



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_SWARM_START_TIME { \
    12991, \
    "SWARM_START_TIME", \
    1, \
    {  { "swarm_start_time", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_swarm_start_time_t, swarm_start_time) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_SWARM_START_TIME { \
    "SWARM_START_TIME", \
    1, \
    {  { "swarm_start_time", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_swarm_start_time_t, swarm_start_time) }, \
         } \
}
#endif

/**
 * @brief Pack a swarm_start_time message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param swarm_start_time  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_swarm_start_time_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint64_t swarm_start_time)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_START_TIME_LEN];
    _mav_put_uint64_t(buf, 0, swarm_start_time);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SWARM_START_TIME_LEN);
#else
    mavlink_swarm_start_time_t packet;
    packet.swarm_start_time = swarm_start_time;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SWARM_START_TIME_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SWARM_START_TIME;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_SWARM_START_TIME_MIN_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_CRC);
}

/**
 * @brief Pack a swarm_start_time message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param swarm_start_time  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_swarm_start_time_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint64_t swarm_start_time)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_START_TIME_LEN];
    _mav_put_uint64_t(buf, 0, swarm_start_time);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SWARM_START_TIME_LEN);
#else
    mavlink_swarm_start_time_t packet;
    packet.swarm_start_time = swarm_start_time;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SWARM_START_TIME_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SWARM_START_TIME;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_SWARM_START_TIME_MIN_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_CRC);
}

/**
 * @brief Encode a swarm_start_time struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param swarm_start_time C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_swarm_start_time_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_swarm_start_time_t* swarm_start_time)
{
    return mavlink_msg_swarm_start_time_pack(system_id, component_id, msg, swarm_start_time->swarm_start_time);
}

/**
 * @brief Encode a swarm_start_time struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param swarm_start_time C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_swarm_start_time_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_swarm_start_time_t* swarm_start_time)
{
    return mavlink_msg_swarm_start_time_pack_chan(system_id, component_id, chan, msg, swarm_start_time->swarm_start_time);
}

/**
 * @brief Send a swarm_start_time message
 * @param chan MAVLink channel to send the message
 *
 * @param swarm_start_time  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_swarm_start_time_send(mavlink_channel_t chan, uint64_t swarm_start_time)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_START_TIME_LEN];
    _mav_put_uint64_t(buf, 0, swarm_start_time);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_START_TIME, buf, MAVLINK_MSG_ID_SWARM_START_TIME_MIN_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_CRC);
#else
    mavlink_swarm_start_time_t packet;
    packet.swarm_start_time = swarm_start_time;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_START_TIME, (const char *)&packet, MAVLINK_MSG_ID_SWARM_START_TIME_MIN_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_CRC);
#endif
}

/**
 * @brief Send a swarm_start_time message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_swarm_start_time_send_struct(mavlink_channel_t chan, const mavlink_swarm_start_time_t* swarm_start_time)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_swarm_start_time_send(chan, swarm_start_time->swarm_start_time);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_START_TIME, (const char *)swarm_start_time, MAVLINK_MSG_ID_SWARM_START_TIME_MIN_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_CRC);
#endif
}

#if MAVLINK_MSG_ID_SWARM_START_TIME_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_swarm_start_time_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint64_t swarm_start_time)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, swarm_start_time);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_START_TIME, buf, MAVLINK_MSG_ID_SWARM_START_TIME_MIN_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_CRC);
#else
    mavlink_swarm_start_time_t *packet = (mavlink_swarm_start_time_t *)msgbuf;
    packet->swarm_start_time = swarm_start_time;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_START_TIME, (const char *)packet, MAVLINK_MSG_ID_SWARM_START_TIME_MIN_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_LEN, MAVLINK_MSG_ID_SWARM_START_TIME_CRC);
#endif
}
#endif

#endif

// MESSAGE SWARM_START_TIME UNPACKING


/**
 * @brief Get field swarm_start_time from swarm_start_time message
 *
 * @return  
 */
static inline uint64_t mavlink_msg_swarm_start_time_get_swarm_start_time(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Decode a swarm_start_time message into a struct
 *
 * @param msg The message to decode
 * @param swarm_start_time C-struct to decode the message contents into
 */
static inline void mavlink_msg_swarm_start_time_decode(const mavlink_message_t* msg, mavlink_swarm_start_time_t* swarm_start_time)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    swarm_start_time->swarm_start_time = mavlink_msg_swarm_start_time_get_swarm_start_time(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_SWARM_START_TIME_LEN? msg->len : MAVLINK_MSG_ID_SWARM_START_TIME_LEN;
        memset(swarm_start_time, 0, MAVLINK_MSG_ID_SWARM_START_TIME_LEN);
    memcpy(swarm_start_time, _MAV_PAYLOAD(msg), len);
#endif
}
