#ifndef _OLED_H_
#define _OLED_H_

#include "stm32f4xx_hal.h"	//链接HAL库

//控制宏 将命令宏定义为字符 便于屏幕滚动函数中参数的填写
#define LEFT 			0x27
#define RIGHT 		0x26
#define UP 				0X29
#define UP_LEFT		0x2A
#define UP_RIGHT	0x29
#define ON				0xA7
#define OFF				0xA6

/* 设置坐标点的状态 */
typedef enum 
{
	SET_PIXEL = 0x01,
  RESET_PIXEL = 0x00, 
} PixelStatus;


/* **************** 功能函数声明 **************** */

/* **************** 系统底层函数 不需要用户调用 **************** */
//写数据，硬件IIC使用
void HAL_I2C_WriteByte(uint8_t addr,uint8_t data);
//写命令
void WriteCmd(uint8_t IIC_Command);
//写数据
void WriteDat(uint8_t IIC_Data);
//设置坐标像素点数据
void OLED_SetPixel(int16_t x, int16_t y, uint8_t set_pixel);
//屏幕内容取反显示
void OLED_DisplayMode(uint8_t mode);


/* **************** 用户函数 **************** */
//初始化OLED
void OLED_Init(void);
//开启电荷泵
void OLED_ON(void);
//关闭电荷泵
void OLED_OFF(void);
//刷新缓冲区数据到GDDRAM
void OLED_RefreshRAM(void);
//清除数据缓冲区OLED_RAM
void OLED_ClearRAM(void);
//全屏填充
void OLED_FullyFill(uint8_t fill_Data);
//清屏
void OLED_FullyClear(void);
//获得坐标像素点数据
PixelStatus OLED_GetPixel(int16_t x, int16_t y);
//显示英文字符串
void OLED_ShowStr(int16_t x, int16_t y, uint8_t ch[], uint8_t TextSize);
//显示中文字符串
void OLED_ShowCN(int16_t x, int16_t y, uint8_t* ch);
//显示中英文混合文字
void OLED_ShowMixedCH(int16_t x, int16_t y, uint8_t* ch);
//显示图片
void OLED_DrawBMP(int16_t x0,int16_t y0,int16_t L,int16_t H);
//区域填充
void OLED_AreaFill(int16_t x0,int16_t y0,int16_t L,int16_t H, uint8_t fill_data);
//区域清除
void OLED_AreaClear(int16_t x0,int16_t y0,int16_t L,int16_t H);
//全屏翻转显示
void OLED_FullyToggle(void);
//区域翻转显示
void OLED_AreaToggle(int16_t x0,int16_t y0,int16_t L,int16_t H);
//全屏垂直滚动播放 只能向上滚动
void OLED_VerticalShift(void);
//全屏水平滚动播放
void OLED_HorizontalShift(uint8_t direction);
//全屏左上或右上滚动播放
void OLED_VerticalAndHorizontalShift(uint8_t direction);
//停止滚动
void OLED_ShiftDisable(void);
//屏幕亮度调节
void OLED_IntensityControl(uint8_t intensity);


#endif



