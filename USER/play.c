#include "play.h"
#include "string.h"
#include "usart.h"

uint8_t play_buffer_array[50] = {0};

void play_num(uint8_t num)
{
  memset(play_buffer_array, 0x00, sizeof(play_buffer_array));
  sprintf((char*)play_buffer_array, "本次药物共计%d颗请确认", num);
  HAL_UART_Transmit(&huart2, play_buffer_array, sizeof(play_buffer_array), 1000);
  HAL_Delay(3000);
}
void flum_talk()
{
	memset(play_buffer_array, 0x00, sizeof(play_buffer_array));
  sprintf((char*)play_buffer_array, "周围气体异常，请注意");
  HAL_UART_Transmit(&huart2, play_buffer_array, sizeof(play_buffer_array), 1000);
  HAL_Delay(3000);
}

