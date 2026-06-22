#ifndef _MQTT_H_
#define _MQTT_H_

#include <stdint.h>

/* MQTT packet types */
#define MQTT_CONNECT     0x10
#define MQTT_CONNACK     0x20
#define MQTT_PUBLISH     0x30
#define MQTT_PUBACK      0x40
#define MQTT_SUBSCRIBE   0x82
#define MQTT_SUBACK      0x90
#define MQTT_PINGREQ     0xC0
#define MQTT_PINGRESP    0xD0
#define MQTT_DISCONNECT  0xE0

/* ===== User-configurable ===== */
#define MQTT_CLIENT_ID   "ln6eiono"
#define MQTT_USERNAME    "fglorccdbqzqh8ff"
#define MQTT_PASSWORD    "fyAoTYYQOZ"
#define MQTT_BROKER_IP   "sh-5-mqtt.iot-api.com"
#define MQTT_BROKER_PORT 1883
#define MQTT_KEEPALIVE   60

/* Topic for publishing sensor data */
#define MQTT_TOPIC_DATA  "pill/data"
/* Topic for receiving medication schedule */
#define MQTT_TOPIC_CMD   "pill/cmd"

/* ===== Public API ===== */

/* Build MQTT CONNECT packet, returns packet length */
uint16_t mqtt_build_connect(uint8_t *buf, uint16_t buf_size);

/* Build MQTT PUBLISH packet, returns packet length */
uint16_t mqtt_build_publish(uint8_t *buf, uint16_t buf_size,
                            const char *topic, const uint8_t *payload);

/* Build MQTT SUBSCRIBE packet, returns packet length */
uint16_t mqtt_build_subscribe(uint8_t *buf, uint16_t buf_size,
                              const char *topic);

/* Build MQTT PINGREQ packet (2 bytes), returns 2 */
uint16_t mqtt_build_ping(uint8_t *buf);

/* Parse incoming MQTT data, extract PUBLISH payload to out_buf.
   Returns payload length, or 0 if no complete PUBLISH found.
   Caller advances data pointer by returned + overhead bytes. */
uint16_t mqtt_parse_publish(const uint8_t *data, uint16_t len,
                            uint8_t *out_buf, uint16_t out_size);

#endif
