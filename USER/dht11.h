#ifndef DHT11_H_
#define DHT11_H_

#include "main.h"

/* Настройки */
#define DHT_TIMEOUT 				10000	//Количество итераций, после которых функция вернёт пустые значения
#define DHT_POLLING_CONTROL			1		//启用传感器轮询检测
#define DHT_POLLING_INTERVAL_DHT11	2000	//Интервал опроса DHT11 (0.5 Гц по даташиту). Можно поставить 1500, будет работать
#define DHT_POLLING_INTERVAL_DHT22	1000	//轮询间隔 DHT22 (1 Гц по даташиту)
#define DHT_IRQ_CONTROL						//传感器与主机通讯期间关闭中断
/* 数据结构，湿度与温度 */
typedef struct {
	float hum;
	float temp;
} DHT_data;

/* 传感器类型 */
typedef enum {
	DHT11,
	DHT22
} DHT_type;

/*  传感器数据结构体  */
typedef struct {
	GPIO_TypeDef *DHT_Port;	//端口 (GPIOA, GPIOB, etc)
	uint16_t DHT_Pin;		//引脚 (GPIO_PIN_0, GPIO_PIN_1, etc)
	DHT_type type;			//传感器类型 (DHT11 或 DHT22)
	uint8_t pullUp;			//是否拉高引脚 (GPIO_NOPULL - нет, GPIO_PULLUP - да)

	//传感器轮询频率控制，不要填写值！
	#if DHT_POLLING_CONTROL == 1
	uint32_t lastPollingTime;//上次传感器轮询时间
	float lastTemp;			 //最新温度
	float lastHum;			 //最新湿度
	#endif
} DHT_sensor;


/* Прототипы функций */
DHT_data DHT_getData(DHT_sensor *sensor); //获取传感器数据


#endif


