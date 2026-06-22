#ifndef _PROTO_H_
#define _PROTO_H_

#include "stdint.h"

/* ========== 设备标识 ========== */
#define DEVICE_ID        "pill_001"

/* ========== 消息类型字符串 ========== */
#define MSG_HELLO        "hello"
#define MSG_SENSOR       "sensor"
#define MSG_ALARM        "alarm"
#define MSG_TAKEN        "taken"

/* ========== 报警码 ========== */
#define ALARM_SMOKE      "smoke"

/* ========== 全局消息序号 ========== */
extern uint16_t g_msg_seq;

/* ========== 消息构建函数 ========== */

uint16_t proto_build_hello(uint8_t *buf, uint16_t buf_size,
                           const char *fw_ver, uint8_t pill_remain);

uint16_t proto_build_sensor(uint8_t *buf, uint16_t buf_size,
                            float temp, float humi, uint16_t smoke);

uint16_t proto_build_alarm(uint8_t *buf, uint16_t buf_size,
                           const char *code, uint16_t value);

uint16_t proto_build_taken(uint8_t *buf, uint16_t buf_size,
                           uint8_t id, const char *plan_time,
                           const char *real_time, uint8_t num);

#endif
