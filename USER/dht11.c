#include "DHT11.h"
/**
  * @brief  DHT11 数字温湿度传感器驱动函数
  * @param  void
  * @retval void
	* DHT11采用单总线协议与单片机通信
  * 传感器上电后，要等待 1s 以越过不稳定状态，在此期间无需发送任何指令
	* 8bit 湿度整数数据+8bit 湿度小数数据+8bit 温度整数数据+8bit 温度小数数据+8bit 校验和
 **/
#define lineDown() 		HAL_GPIO_WritePin(sensor->DHT_Port, sensor->DHT_Pin, GPIO_PIN_RESET)
#define lineUp()		HAL_GPIO_WritePin(sensor->DHT_Port, sensor->DHT_Pin, GPIO_PIN_SET)
#define getLine()		(HAL_GPIO_ReadPin(sensor->DHT_Port, sensor->DHT_Pin) == GPIO_PIN_SET)
#define Delay(d)		HAL_Delay(d)
/**
  * @brief  DHT11 输出端口配置函数
  * @param  
  * @retval void
 **/
static void goToOutput(DHT_sensor *sensor) {
	GPIO_InitTypeDef GPIO_InitStruct = {0};

  //首先将总线拉高（总线初始化）
  lineUp();

  //配置引脚口模式 
  GPIO_InitStruct.Pin = sensor->DHT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD; 	//开漏输出
  GPIO_InitStruct.Pull = sensor->pullUp;		    //拉高引脚

  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;     //引脚高速输出
  HAL_GPIO_Init(sensor->DHT_Port, &GPIO_InitStruct);   //引脚初始化（结构体赋值） 
}
/**
  * @brief  DHT11 输入端口配置函数
  * @param  
  * @retval void
 **/
static void goToInput(DHT_sensor *sensor) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  //配置引脚口模式 
  GPIO_InitStruct.Pin = sensor->DHT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = sensor->pullUp;		//拉高引脚
  HAL_GPIO_Init(sensor->DHT_Port, &GPIO_InitStruct);
}

DHT_data DHT_getData(DHT_sensor *sensor) {
	DHT_data data = {-128.0f, -128.0f};  //数据初始化
	
	#if DHT_POLLING_CONTROL == 1
	/* 传感器轮询速率 */
	// 确定轮询间隔
	uint16_t pollingInterval;
	if (sensor->type == DHT11) {    //确定使用型号
		pollingInterval = DHT_POLLING_INTERVAL_DHT11;
	} else {
		pollingInterval = DHT_POLLING_INTERVAL_DHT22;
	}

	//如果查询时间未到，最新数据不变
	if ((HAL_GetTick() - sensor->lastPollingTime < pollingInterval) && sensor->lastPollingTime != 0) {
		data.hum = sensor->lastHum;
		data.temp = sensor->lastTemp;
		return data;
	}
	sensor->lastPollingTime = HAL_GetTick()+1;
	#endif

	/* 
	从传感器中获取数据
	初始发送引脚 "发送复位信号"
	主机拉低总线至少 18ms，然后再拉高总线
	 */
	goToOutput(sensor);
	//主机拉低总线18ms
	lineDown();
	Delay(18);
	//主机拉高总线
	lineUp();
	goToInput(sensor);


	#ifdef DHT_IRQ_CONTROL
	//禁用中断
	// DHT11 时序要求非常严格，所以在操作时序的时候，为了防止中断干扰总线时序，先关闭总中断，操作完毕后再打开总中断
	__disable_irq();
	#endif
	/* 等待DHT响应 */
	uint16_t timeout = 0;
	//检测主机高电平时间
	while(getLine()) {
		timeout++;     
		if (timeout > DHT_TIMEOUT) {  //超时说明主机未成功响应，失败，打开中断
			#ifdef DHT_IRQ_CONTROL
			__enable_irq();
			#endif
			//未响应则传感器不存在
			//将温度与湿度数据重置
			//не получать фантомные значения
			sensor->lastHum = -128.0f;
			sensor->lastTemp = -128.0f;

			return data;
		}
	}
	//
	timeout = 0;
	//检测DHT低电平时间
	while(!getLine()) {
		timeout++;
		if (timeout > DHT_TIMEOUT) {
			#ifdef DHT_IRQ_CONTROL
			__enable_irq();
			#endif
			//超时说明DHT未成功响应，失败，打开中断
			//将温度与湿度数据重置
			//не получать фантомные значения
			sensor->lastHum = -128.0f;
			sensor->lastTemp = -128.0f;

			return data;
		}
	}
	timeout = 0;
	//检测DHT高电平时间
	while(getLine()) {
		timeout++;
		if (timeout > DHT_TIMEOUT) {
				//超时说明DHT未成功响应，失败，打开中断
			#ifdef DHT_IRQ_CONTROL
			__enable_irq();
			#endif
			return data;
		}
	}
	
	/* 接收数据 */
	uint8_t rawData[5] = {0,0,0,0,0};       //1次完整的数据为5字节
	for(uint8_t a = 0; a < 5; a++) {        //处理5个数据
		for(uint8_t b = 7; b != 255; b--) {
			uint16_t hT = 0, lT = 0;
			//使用两个计数器 hT 和 lT 来测量信号线在高电平和低电平的持续时间
			while(!getLine() && lT != 65535) lT++;
			//Пока линия в высоком уровне, инкремент переменной hT
			timeout = 0;
			while(getLine()&& hT != 65535) hT++;
			//Если hT больше lT, то пришла единица
			if(hT > lT) rawData[a] |= (1<<b);
			//如果高电平持续时间 hT 大于低电平持续时间 lT，则认为接收到的是二进制 1
		}
	}

    #ifdef DHT_IRQ_CONTROL
	//Включение прерываний после приёма данных
	__enable_irq();
    #endif

	/* 数据检测 */
	if((uint8_t)(rawData[0] + rawData[1] + rawData[2] + rawData[3]) == rawData[4]) {
		//Если контрольная сумма совпадает, то конвертация и возврат полученных значений
		if (sensor->type == DHT22) {
			data.hum = (float)(((uint16_t)rawData[0]<<8) | rawData[1])*0.1f;
			//校验和一致，说明数据正确
			if(!(rawData[2] & (1<<7))) {
				data.temp = (float)(((uint16_t)rawData[2]<<8) | rawData[3])*0.1f;
			}	else {
				rawData[2] &= ~(1<<7);
				data.temp = (float)(((uint16_t)rawData[2]<<8) | rawData[3])*-0.1f;
			}
		}
		if (sensor->type == DHT11) {
			data.hum = (float)rawData[0];
			data.temp = (float)rawData[2];
		}
	}
	
	#if DHT_POLLING_CONTROL == 1
	sensor->lastHum = data.hum;
	sensor->lastTemp = data.temp;
	#endif

	return data;	
}


