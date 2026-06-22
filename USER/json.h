#ifndef _JSON_H_
#define _JSON_H_

#include "stdint.h"

extern uint8_t oled_buffer_array[100];
extern uint8_t t1n, t2n, t3n;
extern uint16_t n, t1, t2, t3;

void json_analysis_and_display_time(void);

#endif

