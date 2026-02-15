#pragma once
// MESSAGE GCS_CHECK PACKING

#define MAVLINK_MSG_ID_GCS_CHECK 12923


typedef struct __mavlink_gcs_check_t {
 int32_t tx; /*<   */
 int32_t rx; /*<   */
 float test3; /*<   */
} mavlink_gcs_check_t;

#define MAVLINK_MSG_ID_GCS_CHECK_LEN 12
#define MAVLINK_MSG_ID_GCS_CHECK_MIN_LEN 12
#define MAVLINK_MSG_ID_12923_LEN 12
#define MAVLINK_MSG_ID_12923_MIN_LEN 12

#define MAVLINK_MSG_ID_GCS_CHECK_CRC 74
#define MAVLINK_MSG_ID_12923_CRC 74



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_GCS_CHECK { \
    12923, \
    "GCS_CHECK", \
    3, \
    {  { "tx", NULL, MAVLINK_TYPE_INT32_T, 0, 0, offsetof(mavlink_gcs_check_t, tx) }, \
         { "rx", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_gcs_check_t, rx) }, \
         { "test3", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_gcs_check_t, test3) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_GCS_CHECK { \
    "GCS_CHECK", \
    3, \
    {  { "tx", NULL, MAVLINK_TYPE_INT32_T, 0, 0, offsetof(mavlink_gcs_check_t, tx) }, \
         { "rx", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_gcs_check_t, rx) }, \
         { "test3", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_gcs_check_t, test3) }, \
         } \
}
#endif

/**
 * @brief Pack a gcs_check message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param tx   
 * @param rx   
 * @param test3   
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_gcs_check_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               int32_t tx, int32_t rx, float test3)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GCS_CHECK_LEN];
    _mav_put_int32_t(buf, 0, tx);
    _mav_put_int32_t(buf, 4, rx);
    _mav_put_float(buf, 8, test3);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GCS_CHECK_LEN);
#else
    mavlink_gcs_check_t packet;
    packet.tx = tx;
    packet.rx = rx;
    packet.test3 = test3;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GCS_CHECK_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GCS_CHECK;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_GCS_CHECK_MIN_LEN, MAVLINK_MSG_ID_GCS_CHECK_LEN, MAVLINK_MSG_ID_GCS_CHECK_CRC);
}

/**
 * @brief Pack a gcs_check message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param tx   
 * @param rx   
 * @param test3   
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_gcs_check_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   int32_t tx,int32_t rx,float test3)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GCS_CHECK_LEN];
    _mav_put_int32_t(buf, 0, tx);
    _mav_put_int32_t(buf, 4, rx);
    _mav_put_float(buf, 8, test3);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_GCS_CHECK_LEN);
#else
    mavlink_gcs_check_t packet;
    packet.tx = tx;
    packet.rx = rx;
    packet.test3 = test3;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_GCS_CHECK_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_GCS_CHECK;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_GCS_CHECK_MIN_LEN, MAVLINK_MSG_ID_GCS_CHECK_LEN, MAVLINK_MSG_ID_GCS_CHECK_CRC);
}

/**
 * @brief Encode a gcs_check struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param gcs_check C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_gcs_check_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_gcs_check_t* gcs_check)
{
    return mavlink_msg_gcs_check_pack(system_id, component_id, msg, gcs_check->tx, gcs_check->rx, gcs_check->test3);
}

/**
 * @brief Encode a gcs_check struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param gcs_check C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_gcs_check_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_gcs_check_t* gcs_check)
{
    return mavlink_msg_gcs_check_pack_chan(system_id, component_id, chan, msg, gcs_check->tx, gcs_check->rx, gcs_check->test3);
}

/**
 * @brief Send a gcs_check message
 * @param chan MAVLink channel to send the message
 *
 * @param tx   
 * @param rx   
 * @param test3   
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_gcs_check_send(mavlink_channel_t chan, int32_t tx, int32_t rx, float test3)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_GCS_CHECK_LEN];
    _mav_put_int32_t(buf, 0, tx);
    _mav_put_int32_t(buf, 4, rx);
    _mav_put_float(buf, 8, test3);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GCS_CHECK, buf, MAVLINK_MSG_ID_GCS_CHECK_MIN_LEN, MAVLINK_MSG_ID_GCS_CHECK_LEN, MAVLINK_MSG_ID_GCS_CHECK_CRC);
#else
    mavlink_gcs_check_t packet;
    packet.tx = tx;
    packet.rx = rx;
    packet.test3 = test3;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GCS_CHECK, (const char *)&packet, MAVLINK_MSG_ID_GCS_CHECK_MIN_LEN, MAVLINK_MSG_ID_GCS_CHECK_LEN, MAVLINK_MSG_ID_GCS_CHECK_CRC);
#endif
}

/**
 * @brief Send a gcs_check message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_gcs_check_send_struct(mavlink_channel_t chan, const mavlink_gcs_check_t* gcs_check)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_gcs_check_send(chan, gcs_check->tx, gcs_check->rx, gcs_check->test3);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GCS_CHECK, (const char *)gcs_check, MAVLINK_MSG_ID_GCS_CHECK_MIN_LEN, MAVLINK_MSG_ID_GCS_CHECK_LEN, MAVLINK_MSG_ID_GCS_CHECK_CRC);
#endif
}

#if MAVLINK_MSG_ID_GCS_CHECK_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_gcs_check_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  int32_t tx, int32_t rx, float test3)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_int32_t(buf, 0, tx);
    _mav_put_int32_t(buf, 4, rx);
    _mav_put_float(buf, 8, test3);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GCS_CHECK, buf, MAVLINK_MSG_ID_GCS_CHECK_MIN_LEN, MAVLINK_MSG_ID_GCS_CHECK_LEN, MAVLINK_MSG_ID_GCS_CHECK_CRC);
#else
    mavlink_gcs_check_t *packet = (mavlink_gcs_check_t *)msgbuf;
    packet->tx = tx;
    packet->rx = rx;
    packet->test3 = test3;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_GCS_CHECK, (const char *)packet, MAVLINK_MSG_ID_GCS_CHECK_MIN_LEN, MAVLINK_MSG_ID_GCS_CHECK_LEN, MAVLINK_MSG_ID_GCS_CHECK_CRC);
#endif
}
#endif

#endif

// MESSAGE GCS_CHECK UNPACKING


/**
 * @brief Get field tx from gcs_check message
 *
 * @return   
 */
static inline int32_t mavlink_msg_gcs_check_get_tx(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  0);
}

/**
 * @brief Get field rx from gcs_check message
 *
 * @return   
 */
static inline int32_t mavlink_msg_gcs_check_get_rx(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  4);
}

/**
 * @brief Get field test3 from gcs_check message
 *
 * @return   
 */
static inline float mavlink_msg_gcs_check_get_test3(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Decode a gcs_check message into a struct
 *
 * @param msg The message to decode
 * @param gcs_check C-struct to decode the message contents into
 */
static inline void mavlink_msg_gcs_check_decode(const mavlink_message_t* msg, mavlink_gcs_check_t* gcs_check)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    gcs_check->tx = mavlink_msg_gcs_check_get_tx(msg);
    gcs_check->rx = mavlink_msg_gcs_check_get_rx(msg);
    gcs_check->test3 = mavlink_msg_gcs_check_get_test3(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_GCS_CHECK_LEN? msg->len : MAVLINK_MSG_ID_GCS_CHECK_LEN;
        memset(gcs_check, 0, MAVLINK_MSG_ID_GCS_CHECK_LEN);
    memcpy(gcs_check, _MAV_PAYLOAD(msg), len);
#endif
}
