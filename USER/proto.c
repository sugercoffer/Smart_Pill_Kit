#include "proto.h"
#include "stdio.h"
#include "string.h"

uint16_t g_msg_seq = 0;

/* ========== 内部辅助：写入信封头部 ========== */
static uint16_t proto_write_head(uint8_t *buf, uint16_t buf_size,
                                 const char *type)
{
    return snprintf((char*)buf, buf_size,
        "{\"type\":\"%s\",\"dev\":\"" DEVICE_ID "\",\"seq\":%u,",
        type, g_msg_seq++);
}

/* ========== 设备上线 ========== */
uint16_t proto_build_hello(uint8_t *buf, uint16_t buf_size,
                           const char *fw_ver, uint8_t pill_remain)
{
    uint16_t len = proto_write_head(buf, buf_size, MSG_HELLO);
    len += snprintf((char*)buf + len, buf_size - len,
        "\"fw\":\"%s\",\"remain\":%u}", fw_ver, pill_remain);
    return len;
}

/* ========== 传感器数据 ========== */
uint16_t proto_build_sensor(uint8_t *buf, uint16_t buf_size,
                            float temp, float humi, uint16_t smoke)
{
    uint16_t len = proto_write_head(buf, buf_size, MSG_SENSOR);
    len += snprintf((char*)buf + len, buf_size - len,
        "\"temp\":%.1f,\"humi\":%.1f,\"smoke\":%u}", temp, humi, smoke);
    return len;
}

/* ========== 报警 ========== */
uint16_t proto_build_alarm(uint8_t *buf, uint16_t buf_size,
                           const char *code, uint16_t value)
{
    uint16_t len = proto_write_head(buf, buf_size, MSG_ALARM);
    len += snprintf((char*)buf + len, buf_size - len,
        "\"code\":\"%s\",\"val\":%u}", code, value);
    return len;
}

/* ========== 服药完成 ========== */
uint16_t proto_build_taken(uint8_t *buf, uint16_t buf_size,
                           uint8_t id, const char *plan_time,
                           const char *real_time, uint8_t num)
{
    uint16_t len = proto_write_head(buf, buf_size, MSG_TAKEN);
    len += snprintf((char*)buf + len, buf_size - len,
        "\"id\":%u,\"plan\":\"%s\",\"real\":\"%s\",\"num\":%u}",
        id, plan_time, real_time, num);
    return len;
}
