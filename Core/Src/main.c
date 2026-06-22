/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "i2c.h"
#include "rtc.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "motor.h"
#include "play.h"

#include "wifiinit.h"
//#include "motor.h"
#include "dht11.h"
#include "oled.h"
#include <string.h>
#include "json.h"
#include "stm32f4xx_hal.h"
#include "esp01s.h"
#include <stdio.h>
#include "proto.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define beep_on(); HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_SET);
#define beep_off(); HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_RESET);
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint16_t temp = 0;
uint16_t humi = 0,flag=0;
uint16_t fumes_data = 0,start_flag=0;
uint8_t ch[4]={0,1,2,3};
uint8_t mqtt_send_buffer_array[200] = {0};
uint8_t time_num = 0;
uint8_t warring_time = 150;
uint8_t t_flag = 0,flum_flag=0;
uint8_t dht11_buffer_array[50]={0};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_RTC_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  static DHT_sensor dht11_sensor = {GPIOB, GPIO_PIN_0, DHT11, GPIO_NOPULL};   //用于DHT11初始化时的传递参数用
  beep_off();
  OLED_Init();
	OLED_FullyClear();
	OLED_DrawBMP(32,0,64,64);
  at_connect_wifi();                                             //连接网络
  at_get_and_set_current_time();                                 //获取准确时间并校准RTC
  HAL_RTC_GetTime(&hrtc, &rtc_time_struct, RTC_FORMAT_BIN);
  HAL_RTC_GetDate(&hrtc, &rtc_date_struct, RTC_FORMAT_BIN);
  OLED_FullyClear();

  /* hello */
  memset(mqtt_send_buffer_array,0x00,sizeof(mqtt_send_buffer_array));
  proto_build_hello(mqtt_send_buffer_array,sizeof(mqtt_send_buffer_array),"1.0.0",30);
  esp01s_mqtt_publish_up(mqtt_send_buffer_array);
  memset(oled_buffer_array, 0x00, sizeof(oled_buffer_array));
  sprintf((char*)oled_buffer_array, "Time 20%02d-%02d-%02d %02d:%02d", 
  rtc_date_struct.Year, rtc_date_struct.Month, rtc_date_struct.Date,
  rtc_time_struct.Hours, rtc_time_struct.Minutes);             //将时间存入，准备显示
	
  OLED_ShowStr(0, 0, oled_buffer_array, 1);
  at_set_sub_topic();                                            //连接服务器，进行主题订阅
  json_analysis_and_display_time();                              //如果订阅后有信息，解包信息（设定的吃药时间）
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		HAL_Delay(1000);
    time_num++;
    warring_time++;
    if(warring_time > 200)
    warring_time = 200;
		/* 该标志位置1时，处理数据 */
    if(esp_it_receive_finish == 1)                               
    {                                     
      memset(esp_get_data_array, 0x00, sizeof(esp_get_data_array));
      memset(esp_get_time_json_string, 0x00, sizeof(esp_get_time_json_string));
      esp01s_get_data(5000, esp_get_data_array);
      for(int i =0; i < sizeof(esp_get_data_array); i++)
      {
        if(esp_get_data_array[i] == 0x7b)
          esp_get_data_array_start_length = i;
        else if(esp_get_data_array[i] == 0x7d)
        {
          esp_get_data_array_end_length = i;
          break;
        }
      }   
			strncpy((char*)esp_get_time_json_string, (char*)esp_get_data_array+esp_get_data_array_start_length, esp_get_data_array_end_length-esp_get_data_array_start_length+1);
			json_analysis_and_display_time();
      esp_it_receive_finish = 0;
			
    }
    /* 每10秒读取一次RTC时间 */
    if(time_num%10 == 0)                                 
    {
		  HAL_RTC_GetTime(&hrtc, &rtc_time_struct, RTC_FORMAT_BIN);
      HAL_RTC_GetDate(&hrtc, &rtc_date_struct, RTC_FORMAT_BIN);
      memset(oled_buffer_array, 0x00, sizeof(oled_buffer_array));
      sprintf((char*)oled_buffer_array, "Time 20%02d-%02d-%02d %02d:%02d", 
				rtc_date_struct.Year, rtc_date_struct.Month, rtc_date_struct.Date,
				rtc_time_struct.Hours, rtc_time_struct.Minutes);
      OLED_ShowStr(0, 0, oled_buffer_array, 1);
    }
		    /* 到达预定吃药时间 */
		 if(time_num%10 == 0 && warring_time > 120)                   
    {
      if(n == 2)
      {
        if(rtc_time_struct.Hours == t1/100 && rtc_time_struct.Minutes == t1%100)
          t_flag = 1;
        else if(rtc_time_struct.Hours == t2/100 && rtc_time_struct.Minutes == t2%100)
          t_flag = 2;
				else
          t_flag = 0;
      }
      else if(n == 3)
      {
        if(rtc_time_struct.Hours == t1/100 &&  rtc_time_struct.Minutes == t1%100)
          t_flag = 1;
        else if(rtc_time_struct.Hours == t2/100 && rtc_time_struct.Minutes == t2%100)
          t_flag = 2;
        else if(rtc_time_struct.Hours == t3/100 && rtc_time_struct.Minutes == t3%100)
          t_flag = 3;
        else
          t_flag = 0;
       }
      if(t_flag)                       //到达时间  
      {
        warring_time = 0;
        motor_forward();
        while(HAL_GPIO_ReadPin(INF_GPIO_Port, INF_Pin) == GPIO_PIN_RESET)
        {
          beep_on(); 
          HAL_Delay(500);
          beep_off();
          HAL_Delay(500);
        }
        beep_off();
        HAL_Delay(1000);
        if(t_flag == 1)
          play_num(t1n);
        else if(t_flag == 2)
          play_num(t2n);
        else if(t_flag == 3)
          play_num(t3n);
        HAL_RTC_GetTime(&hrtc, &rtc_time_struct, RTC_FORMAT_BIN);
				HAL_RTC_GetDate(&hrtc, &rtc_date_struct, RTC_FORMAT_BIN);
        memset(mqtt_send_buffer_array, 0x00, sizeof(mqtt_send_buffer_array));
				/* 未检验代码 */
{
            char plan_time[6],real_time[6];
            uint16_t plan_t=(t_flag==1)?t1:(t_flag==2)?t2:t3;
            uint8_t plan_n=(t_flag==1)?t1n:(t_flag==2)?t2n:t3n;
            snprintf(plan_time,sizeof(plan_time),"%02u:%02u",plan_t/100,plan_t%100);
            snprintf(real_time,sizeof(real_time),"%02u:%02u",rtc_time_struct.Hours,rtc_time_struct.Minutes);
            proto_build_taken(mqtt_send_buffer_array,sizeof(mqtt_send_buffer_array),t_flag,plan_time,real_time,plan_n);
        }
        esp01s_mqtt_publish_up(mqtt_send_buffer_array);
      }
      
    }
		
		  /* 每5秒读取一次湿度与温度以及烟感信息 */
		  if(time_num % 5 == 0)
    {
			if(time_num>=31)time_num = 0;
			if(start_flag<2&&time_num==30)start_flag++;  //预热MQ2传感器，至少60秒
      DHT_data dht11_data = DHT_getData(&dht11_sensor);   //读取DHT11数据
      temp = (uint16_t)dht11_data.temp;
      humi = (uint16_t)dht11_data.hum;
			if(start_flag>=2)
			{
				HAL_ADC_Start(&hadc1); 			//启动ADC
				if(HAL_ADC_PollForConversion(&hadc1, 1000) == HAL_OK)
				{
					fumes_data = HAL_ADC_GetValue(&hadc1);                  //获取烟雾传感器数据
					if(fumes_data>500)
					{
						flum_flag=1;			
            memset(mqtt_send_buffer_array, 0x00, sizeof(mqtt_send_buffer_array));
				    proto_build_alarm(mqtt_send_buffer_array,sizeof(mqtt_send_buffer_array),ALARM_SMOKE,fumes_data);
				    esp01s_mqtt_publish_up(mqtt_send_buffer_array);
				    esp01s_mqtt_publish_up(mqtt_send_buffer_array);									
					}
					else
					{
						flum_flag=0;
					}
				}
				else
					fumes_data = 0;		
      memset(mqtt_send_buffer_array, 0x00, sizeof(mqtt_send_buffer_array));
      proto_build_sensor(mqtt_send_buffer_array,sizeof(mqtt_send_buffer_array),(float)temp,(float)humi,fumes_data);
      esp01s_mqtt_publish_up(mqtt_send_buffer_array);			
			}
    }
		/* 气体异常报警 */
		if(flum_flag)
		{
			beep_on(); 
      HAL_Delay(500);
      beep_off();
      HAL_Delay(500);
		  flum_talk();
		}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
