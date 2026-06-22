#include "wifiinit.h"
#include "esp01s.h"
#include "usart.h"
#include "time.h"
#include "string.h"

uint8_t esp_get_time_json_string[100] = {0};
RTC_TimeTypeDef rtc_time_struct = {0};
RTC_DateTypeDef rtc_date_struct = {0};


uint8_t esp_get_data_array_end_length = 0;
uint8_t esp_get_data_array_start_length = 0;
uint8_t esp_get_data_array[255];


/**
  * @brief  连接wifi
  * @param  void
  * @retval void
  **/
void at_connect_wifi()
{
  esp01s_reset();
  HAL_UART_Receive_IT(&huart1, &uart1_rx_data_buffer, 1);
  while(esp01s_sendcmd("ATE0\r\n", "OK"));                            //关闭回传
  while(esp01s_sendcmd("AT+CWMODE=1\r\n", "OK"));      
  while(esp01s_sendcmd("AT+CIPMUX=0\r\n", "OK"));                     //单链接
  while(esp01s_sendcmd("AT+CWJAP=\"AutoLab5109\",\"autolab5109\"\r\n", "OK"));
}
/**
  * @brief  从API接口获取时间戳并完成解析存入RTC
  * @param  void
  * @retval void
  **/
void at_get_and_set_current_time()
{
  
  uint8_t buffer[50] = {0};
  uint32_t time_string = 0;
  rtc_time_t time_struct = {0};
  
  while(esp01s_sendcmd("AT+CIPSTART=\"TCP\",\"api.pinduoduo.com\",80\r\n", "OK"));     //向api.pinduoduo.com，端口80，建立TCP通信
  while(esp01s_sendcmd("AT+CIPMODE=1\r\n", "OK"));                              	      //建立wifi透传
	//无法进入尝试加入AT+CIPSEND
  while(esp01s_senddata("GET http://api.pinduoduo.com/api/server/_stm\r\n"));         //请求UNIX时间戳 
  esp01s_get_data(500, buffer);                                                       //等待数据接收
  esp01s_senddata_exit();																															//发送退出命令
  while(esp01s_sendcmd("AT\r\n", "OK"));                                              //成功退出   
  sscanf((char*)&buffer[15], "%10d", &time_string);                                  
  covUnixTimeStp2Beijing(time_string, &time_struct);                               		//解析时间戳
  rtc_date_struct.Year = time_struct.ui8Year - 2000;
  rtc_date_struct.Month = time_struct.ui8Month;
  rtc_date_struct.Date = time_struct.ui8DayOfMonth;
  
  rtc_time_struct.Hours = time_struct.ui8Hour;
  rtc_time_struct.Minutes = time_struct.ui8Minute;
  rtc_time_struct.Seconds = time_struct.ui8Second;
	
  HAL_RTC_SetTime(&hrtc, &rtc_time_struct, RTC_FORMAT_BIN);   												 //设置RTC时间数据
  HAL_RTC_SetDate(&hrtc, &rtc_date_struct, RTC_FORMAT_BIN);                            //设置RTC日期数据
  
}
/**
  * @brief  连接MQTT服务器
  * @param  void
  * @retval void
	* AT+MQTTUSERCFG=<LinkID>,<scheme>,<"client_id">,<"username">,<"password">,<cert_key_ID>,<CA_ID>,<"path">
	* LinkID：仅支持0
	* scheme：证书校验
	* client_id：MQTT 客户端 ID
	* username：用户名
	* password：密码
	* cert_key_ID：仅支持0
	* CA_ID：仅支持0
	* path：资源路径
**/
void at_set_sub_topic()
{
  while(esp01s_sendcmd("AT+MQTTUSERCFG=0,1,\"ln6eiono\",\"fglorccdbqzqh8ff\",\"fyAoTYYQOZ\",0,0,\"\"\r\n", "OK"));
  while(esp01s_sendcmd("AT+MQTTCONN=0,\"sh-5-mqtt.iot-api.com\",1883,1\r\n", "OK"));
  while(esp01s_sendcmd("AT+MQTTSUB=0,\"attributes/push\",0\r\n", "OK"));

  esp01s_get_data(5000,esp_get_data_array);
  for(int i=0;i<sizeof(esp_get_data_array);i++){
    if(esp_get_data_array[i]==0x7b)esp_get_data_array_start_length=i;
    else if(esp_get_data_array[i]==0x7d){esp_get_data_array_end_length=i;break;}
  }
  strncpy((char*)esp_get_time_json_string,(char*)esp_get_data_array+esp_get_data_array_start_length,esp_get_data_array_end_length-esp_get_data_array_start_length+1);
  esp_it_receive_finish=0;
}


