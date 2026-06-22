#include "motor.h"

#include "gpio.h"

/**
  * @brief  步进电机驱动函数 每电调用一次 药箱转动一个方格
  * @param  void
  * @retval void
  */
void motor_forward()
{
  for(int i = 0; i < 32; i++)
  {
    HAL_GPIO_WritePin(MOTOR1_GPIO_Port, MOTOR1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(MOTOR2_GPIO_Port, MOTOR2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR3_GPIO_Port, MOTOR3_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR4_GPIO_Port, MOTOR4_Pin, GPIO_PIN_RESET);
    HAL_Delay(3);
    HAL_GPIO_WritePin(MOTOR1_GPIO_Port, MOTOR1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR2_GPIO_Port, MOTOR2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(MOTOR3_GPIO_Port, MOTOR3_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR4_GPIO_Port, MOTOR4_Pin, GPIO_PIN_RESET);
    HAL_Delay(3);
    HAL_GPIO_WritePin(MOTOR1_GPIO_Port, MOTOR1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR2_GPIO_Port, MOTOR2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR3_GPIO_Port, MOTOR3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(MOTOR4_GPIO_Port, MOTOR4_Pin, GPIO_PIN_RESET);
    HAL_Delay(3);
    HAL_GPIO_WritePin(MOTOR1_GPIO_Port, MOTOR1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR2_GPIO_Port, MOTOR2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR3_GPIO_Port, MOTOR3_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR4_GPIO_Port, MOTOR4_Pin, GPIO_PIN_SET);
    HAL_Delay(3);
  }
}

