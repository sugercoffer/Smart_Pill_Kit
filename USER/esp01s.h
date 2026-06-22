#ifndef __ESP01S_H
#define __ESP01S_H

#include "stdint.h"

extern uint8_t uart1_rx_data_buffer;
extern uint8_t esp_it_receive_finish;

void esp01s_reset(void);
void esp01s_clear(void);
int esp01s_waitrecive(void);
int esp01s_sendcmd(char* cmd,char* res);
int esp01s_senddata(char* data);
int esp01s_get_data(uint16_t time_out, uint8_t* buff);
void esp01s_senddata_exit(void);
void esp01s_mqtt_send_data(uint8_t *data);
 
#endif 

