#pragma once
// MESSAGE SWARM_REQ_ACK PACKING

#define MAVLINK_MSG_ID_SWARM_REQ_ACK 12989


typedef struct __mavlink_swarm_req_ack_t {
 uint16_t seq; /*<  */
 uint16_t ack; /*<  */
 int16_t unused; /*<  */
} mavlink_swarm_req_ack_t;

#define MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN 6
#define MAVLINK_MSG_ID_SWARM_REQ_ACK_MIN_LEN 6
#define MAVLINK_MSG_ID_12989_LEN 6
#define MAVLINK_MSG_ID_12989_MIN_LEN 6

#define MAVLINK_MSG_ID_SWARM_REQ_ACK_CRC 128
#define MAVLINK_MSG_ID_12989_CRC 128



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_SWARM_REQ_ACK { \
    12989, \
    "SWARM_REQ_ACK", \
    3, \
    {  { "seq", NULL, MAVLINK_TYPE_UINT16_T, 0, 0, offsetof(mavlink_swarm_req_ack_t, seq) }, \
         { "ack", NULL, MAVLINK_TYPE_UINT16_T, 0, 2, offsetof(mavlink_swarm_req_ack_t, ack) }, \
         { "unused", NULL, MAVLINK_TYPE_INT16_T, 0, 4, offsetof(mavlink_swarm_req_ack_t, unused) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_SWARM_REQ_ACK { \
    "SWARM_REQ_ACK", \
    3, \
    {  { "seq", NULL, MAVLINK_TYPE_UINT16_T, 0, 0, offsetof(mavlink_swarm_req_ack_t, seq) }, \
         { "ack", NULL, MAVLINK_TYPE_UINT16_T, 0, 2, offsetof(mavlink_swarm_req_ack_t, ack) }, \
         { "unused", NULL, MAVLINK_TYPE_INT16_T, 0, 4, offsetof(mavlink_swarm_req_ack_t, unused) }, \
         } \
}
#endif

/**
 * @brief Pack a swarm_req_ack message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param seq  
 * @param ack  
 * @param unused  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_swarm_req_ack_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint16_t seq, uint16_t ack, int16_t unused)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN];
    _mav_put_uint16_t(buf, 0, seq);
    _mav_put_uint16_t(buf, 2, ack);
    _mav_put_int16_t(buf, 4, unused);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN);
#else
    mavlink_swarm_req_ack_t packet;
    packet.seq = seq;
    packet.ack = ack;
    packet.unused = unused;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SWARM_REQ_ACK;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_SWARM_REQ_ACK_MIN_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_CRC);
}

/**
 * @brief Pack a swarm_req_ack message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param seq  
 * @param ack  
 * @param unused  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_swarm_req_ack_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint16_t seq,uint16_t ack,int16_t unused)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN];
    _mav_put_uint16_t(buf, 0, seq);
    _mav_put_uint16_t(buf, 2, ack);
    _mav_put_int16_t(buf, 4, unused);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN);
#else
    mavlink_swarm_req_ack_t packet;
    packet.seq = seq;
    packet.ack = ack;
    packet.unused = unused;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SWARM_REQ_ACK;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_SWARM_REQ_ACK_MIN_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_CRC);
}

/**
 * @brief Encode a swarm_req_ack struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param swarm_req_ack C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_swarm_req_ack_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_swarm_req_ack_t* swarm_req_ack)
{
    return mavlink_msg_swarm_req_ack_pack(system_id, component_id, msg, swarm_req_ack->seq, swarm_req_ack->ack, swarm_req_ack->unused);
}

/**
 * @brief Encode a swarm_req_ack struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param swarm_req_ack C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_swarm_req_ack_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_swarm_req_ack_t* swarm_req_ack)
{
    return mavlink_msg_swarm_req_ack_pack_chan(system_id, component_id, chan, msg, swarm_req_ack->seq, swarm_req_ack->ack, swarm_req_ack->unused);
}

/**
 * @brief Send a swarm_req_ack message
 * @param chan MAVLink channel to send the message
 *
 * @param seq  
 * @param ack  
 * @param unused  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_swarm_req_ack_send(mavlink_channel_t chan, uint16_t seq, uint16_t ack, int16_t unused)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN];
    _mav_put_uint16_t(buf, 0, seq);
    _mav_put_uint16_t(buf, 2, ack);
    _mav_put_int16_t(buf, 4, unused);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_REQ_ACK, buf, MAVLINK_MSG_ID_SWARM_REQ_ACK_MIN_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_CRC);
#else
    mavlink_swarm_req_ack_t packet;
    packet.seq = seq;
    packet.ack = ack;
    packet.unused = unused;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_REQ_ACK, (const char *)&packet, MAVLINK_MSG_ID_SWARM_REQ_ACK_MIN_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_CRC);
#endif
}

/**
 * @brief Send a swarm_req_ack message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_swarm_req_ack_send_struct(mavlink_channel_t chan, const mavlink_swarm_req_ack_t* swarm_req_ack)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_swarm_req_ack_send(chan, swarm_req_ack->seq, swarm_req_ack->ack, swarm_req_ack->unused);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_REQ_ACK, (const char *)swarm_req_ack, MAVLINK_MSG_ID_SWARM_REQ_ACK_MIN_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_CRC);
#endif
}

#if MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_swarm_req_ack_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint16_t seq, uint16_t ack, int16_t unused)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint16_t(buf, 0, seq);
    _mav_put_uint16_t(buf, 2, ack);
    _mav_put_int16_t(buf, 4, unused);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_REQ_ACK, buf, MAVLINK_MSG_ID_SWARM_REQ_ACK_MIN_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_CRC);
#else
    mavlink_swarm_req_ack_t *packet = (mavlink_swarm_req_ack_t *)msgbuf;
    packet->seq = seq;
    packet->ack = ack;
    packet->unused = unused;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SWARM_REQ_ACK, (const char *)packet, MAVLINK_MSG_ID_SWARM_REQ_ACK_MIN_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN, MAVLINK_MSG_ID_SWARM_REQ_ACK_CRC);
#endif
}
#endif

#endif

// MESSAGE SWARM_REQ_ACK UNPACKING


/**
 * @brief Get field seq from swarm_req_ack message
 *
 * @return  
 */
static inline uint16_t mavlink_msg_swarm_req_ack_get_seq(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  0);
}

/**
 * @brief Get field ack from swarm_req_ack message
 *
 * @return  
 */
static inline uint16_t mavlink_msg_swarm_req_ack_get_ack(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  2);
}

/**
 * @brief Get field unused from swarm_req_ack message
 *
 * @return  
 */
static inline int16_t mavlink_msg_swarm_req_ack_get_unused(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  4);
}

/**
 * @brief Decode a swarm_req_ack message into a struct
 *
 * @param msg The message to decode
 * @param swarm_req_ack C-struct to decode the message contents into
 */
static inline void mavlink_msg_swarm_req_ack_decode(const mavlink_message_t* msg, mavlink_swarm_req_ack_t* swarm_req_ack)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    swarm_req_ack->seq = mavlink_msg_swarm_req_ack_get_seq(msg);
    swarm_req_ack->ack = mavlink_msg_swarm_req_ack_get_ack(msg);
    swarm_req_ack->unused = mavlink_msg_swarm_req_ack_get_unused(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN? msg->len : MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN;
        memset(swarm_req_ack, 0, MAVLINK_MSG_ID_SWARM_REQ_ACK_LEN);
    memcpy(swarm_req_ack, _MAV_PAYLOAD(msg), len);
#endif
}
