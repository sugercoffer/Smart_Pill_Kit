#ifndef _WIFIINIT_H_
#define _WIFIINIT_H_

#include "rtc.h"
#include "stdint.h"

extern RTC_TimeTypeDef rtc_time_struct;
extern RTC_DateTypeDef rtc_date_struct;
extern uint8_t esp_get_time_json_string[100];

extern uint8_t esp_get_data_array_end_length;
extern uint8_t esp_get_data_array_start_length;
extern uint8_t esp_get_data_array[255];


void at_connect_wifi(void);
void at_get_and_set_current_time(void);
void at_set_sub_topic(void);


#endif

