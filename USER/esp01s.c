/**
  * @fileoverview   用于ESP8266—01通讯使用
**/
#include "esp01s.h"
#include "usart.h"
#include "string.h"
#include "stdio.h"
 
uint8_t uart1_rx_data_buffer = 0;
uint8_t uart1_rx_data_array[255] = {0};

void esp01s_mqtt_publish_up(uint8_t *data)
{
  printf("AT+MQTTPUB=0,\"pill/pill_001/up\",\"%s\",0,0\r\n",data);
  HAL_Delay(100);
}
uint8_t uart1_rx_data_length = 0, uart1_rx_data_length_last = 0;
//uint8_t last = 0, last_last = 0;

uint8_t esp_it_receive_finish = 0;

//串口中断回调函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance == USART1)
  {
    if(uart1_rx_data_length >= (uint8_t)sizeof(uart1_rx_data_array))
    {
      uart1_rx_data_length = 0;
    }
    uart1_rx_data_array[uart1_rx_data_length++] = uart1_rx_data_buffer;
    if(uart1_rx_data_buffer == 0x7d)
		{
			  esp_it_receive_finish = 1;
			
		}

//    last_last = last;
//    last = uart1_rx_data_buffer;
//    if(last_last == 0x43 && last == 0x56)
//    {
//      esp01s_clear();
//      esp_it_receive_finish = 1;
//    }
    HAL_UART_Receive_IT(&huart1, &uart1_rx_data_buffer, 1);
  }
}
 

/**
  * @brief  esp重启函数
  * @param  void
  * @retval void
  */
void esp01s_reset(void)
{
  esp01s_senddata_exit();
  printf("AT+RST\r\n");
  HAL_Delay(3000);
}
 

/**
  * @brief  清空esp01s接收数组的数据
  * @param  void
  * @retval void
  */
void esp01s_clear(void)
{
  memset(uart1_rx_data_array, 0x00, sizeof(uart1_rx_data_array));
  uart1_rx_data_length = 0;
}
 

/**
  * @brief  等待串口数据接收完成
  * @param  void
  * @retval 0：接收完成    1：接收未完成
  */
int esp01s_waitrecive(void)
{
  if(uart1_rx_data_length == 0)
    return 1;

  if(uart1_rx_data_length == uart1_rx_data_length_last)
  {
    uart1_rx_data_length = 0;
    return 0;
  }

  uart1_rx_data_length_last = uart1_rx_data_length;
  return 1;
}
 

/**
  * @brief  esp01s发送命令
  * @param  cmd：命令内容    res：需要回复的内容
  * @retval 0：成功接收回复内容    1：未接收到回复内容
  */
int esp01s_sendcmd(char* cmd, char* res)
{
  uint8_t timeout = 250;

  printf("%s", cmd);
  
  while(timeout --)
  {
    if(esp01s_waitrecive() == 0)
    {
      if(strstr((char*)uart1_rx_data_array, (char*)res) != NULL)
      {
        esp01s_clear();
        return 0;
      }
    }
    HAL_Delay(10);
  }
  
  return 1;
}
 

/**
  * @brief  esp01s发送数据
  * @param  data：需要发送的数据
  * @retval  0：成功   1：失败
  */
int esp01s_senddata(char* data)
{
  esp01s_clear();

  if(esp01s_sendcmd("AT+CIPSEND\r\n",">") == 0)
  {
    printf("%s", data);
    return 0;
  }
  
  return 1;
}
 

/**
  * @brief  接收esp01s返回的数据
  * @param  time_out：等待的时间ms    buff：返回数据存储的数组指针
  * @retval  void
  */
int esp01s_get_data(uint16_t time_out, uint8_t* buff)
{
  uint8_t timeout = 250;
  
  while(time_out--)
  {
    HAL_Delay(1);
  }
  
  while(timeout --)
  {
    if(esp01s_waitrecive() == 0)
    {
      strcpy((char*)buff, (char*)uart1_rx_data_array);
      return 0;
    }
    HAL_Delay(10);
  }
  return 1;
}


/**
  * @brief  esp01s退出发送数据模式
  * @param  void
  * @retval  void
  */
void esp01s_senddata_exit(void)
{
  printf("+++");
  HAL_Delay(25);
  printf("\r\n");
  HAL_Delay(20);
}

void esp01s_mqtt_send_data(uint8_t *data)
{
  printf("AT+MQTTPUB=0,\"cwc/bty/updata\",\"%s\",0,0\r\n", data);
  HAL_Delay(100);
}

