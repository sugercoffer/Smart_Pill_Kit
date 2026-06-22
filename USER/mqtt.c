/**
  * @file    mqtt.c
  * @brief   Minimal MQTT 3.1.1 client over TCP for ESP01S
  */
#include "mqtt.h"
#include <string.h>
#include <stdio.h>

/* ===== MQTT fixed header ===== */
/* Encode remaining length (MQTT variable-length encoding) */
static uint8_t mqtt_encode_len(uint8_t *buf, uint16_t len)
{
    uint8_t encoded[4];
    int i = 0;
    do {
        encoded[i] = len % 128;
        len /= 128;
        if (len > 0) encoded[i] |= 0x80;
        i++;
    } while (len > 0 && i < 4);
    memcpy(buf, encoded, i);
    return i;
}

/* Write big-endian uint16 */
static void mqtt_write_u16(uint8_t *buf, uint16_t val)
{
    buf[0] = (val >> 8) & 0xFF;
    buf[1] = val & 0xFF;
}

/* Write a length-prefixed UTF-8 string */
static uint16_t mqtt_write_str(uint8_t *buf, const char *str)
{
    uint16_t len = (uint16_t)strlen(str);
    mqtt_write_u16(buf, len);
    memcpy(buf + 2, str, len);
    return len + 2;
}

/* ===== Build MQTT CONNECT packet ===== */
uint16_t mqtt_build_connect(uint8_t *buf, uint16_t buf_size)
{
    uint8_t *p = buf;
    uint16_t remaining;
    uint8_t *rem_pos;

    /* Fixed header */
    *p++ = MQTT_CONNECT;
    rem_pos = p++;  /* placeholder for remaining length */

    /* Protocol name "MQTT" */
    *p++ = 0x00;
    *p++ = 0x04;
    *p++ = 'M'; *p++ = 'Q'; *p++ = 'T'; *p++ = 'T';

    /* Protocol level = 4 (MQTT 3.1.1) */
    *p++ = 0x04;

    /* Connect flags: username, password, clean session */
    uint8_t flags = 0x02; /* clean session */
    if (strlen(MQTT_USERNAME) > 0) flags |= 0x80;
    if (strlen(MQTT_PASSWORD) > 0) flags |= 0x40;
    *p++ = flags;

    /* Keepalive */
    mqtt_write_u16(p, MQTT_KEEPALIVE); p += 2;

    /* Client ID */
    p += mqtt_write_str(p, MQTT_CLIENT_ID);

    /* Username */
    if (strlen(MQTT_USERNAME) > 0)
        p += mqtt_write_str(p, MQTT_USERNAME);

    /* Password */
    if (strlen(MQTT_PASSWORD) > 0)
        p += mqtt_write_str(p, MQTT_PASSWORD);

    /* Calculate remaining length (everything after fixed header) */
    remaining = (uint16_t)(p - buf - 2);
    mqtt_encode_len(rem_pos, remaining);

    return (uint16_t)(p - buf);
}

/* ===== Build MQTT PUBLISH packet ===== */
uint16_t mqtt_build_publish(uint8_t *buf, uint16_t buf_size,
                            const char *topic, const uint8_t *payload)
{
    uint8_t *p = buf;
    uint16_t remaining;
    uint8_t *rem_pos;
    uint16_t topic_len = (uint16_t)strlen(topic);
    uint16_t data_len = (uint16_t)strlen((const char *)payload);

    *p++ = MQTT_PUBLISH | 0x00; /* QoS 0 */
    rem_pos = p++;

    /* Topic */
    mqtt_write_u16(p, topic_len); p += 2;
    memcpy(p, topic, topic_len); p += topic_len;

    /* Payload (no packet ID for QoS 0) */
    memcpy(p, payload, data_len); p += data_len;

    remaining = (uint16_t)(p - buf - 2);
    mqtt_encode_len(rem_pos, remaining);

    return (uint16_t)(p - buf);
}

/* ===== Build MQTT SUBSCRIBE packet ===== */
uint16_t mqtt_build_subscribe(uint8_t *buf, uint16_t buf_size,
                              const char *topic)
{
    uint8_t *p = buf;
    uint16_t remaining;
    uint8_t *rem_pos;
    uint16_t topic_len = (uint16_t)strlen(topic);

    *p++ = MQTT_SUBSCRIBE;
    rem_pos = p++;

    /* Packet identifier */
    mqtt_write_u16(p, 1); p += 2;

    /* Topic filter */
    mqtt_write_u16(p, topic_len); p += 2;
    memcpy(p, topic, topic_len); p += topic_len;

    /* QoS 0 */
    *p++ = 0x00;

    remaining = (uint16_t)(p - buf - 2);
    mqtt_encode_len(rem_pos, remaining);

    return (uint16_t)(p - buf);
}

/* ===== Build MQTT PINGREQ packet ===== */
uint16_t mqtt_build_ping(uint8_t *buf)
{
    buf[0] = MQTT_PINGREQ;
    buf[1] = 0x00;
    return 2;
}

/* ===== Parse incoming PUBLISH payload ===== */
uint16_t mqtt_parse_publish(const uint8_t *data, uint16_t len,
                            uint8_t *out_buf, uint16_t out_size)
{
    const uint8_t *p = data;
    const uint8_t *end = data + len;

    /* Need at least: type byte + rem_len + topic_len(2) */
    if (len < 5) return 0;

    /* Check for PUBLISH packet */
    uint8_t type = p[0] & 0xF0;
    if (type != (MQTT_PUBLISH & 0xF0)) return 0;
    p++;

    /* Decode remaining length */
    uint32_t rem_len = 0;
    int shift = 0;
    while (p < end) {
        uint8_t byte = *p++;
        rem_len |= (uint32_t)(byte & 0x7F) << shift;
        if (!(byte & 0x80)) break;
        shift += 7;
        if (shift > 21) return 0;
    }

    /* Read topic length */
    if (p + 2 > end) return 0;
    uint16_t topic_len = ((uint16_t)p[0] << 8) | p[1];
    p += 2;

    /* Skip topic */
    if (p + topic_len > end) return 0;
    p += topic_len;

    /* Skip packet ID if QoS > 0 */
    uint8_t qos = (data[0] >> 1) & 0x03;
    if (qos > 0) {
        if (p + 2 > end) return 0;
        p += 2;
    }

    /* Payload */
    uint16_t payload_len = (uint16_t)(end - p);
    if (payload_len > out_size) payload_len = out_size;
    if (payload_len > 0) {
        memcpy(out_buf, p, payload_len);
        out_buf[payload_len] = '\0';
    }

    return payload_len;
}
