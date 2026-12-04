#ifndef __APP_LED_H__
#define __APP_LED_H__

#include "stm32f10x.h"                  // Device header
#include "led.h"
#include "systerm.h"

//系统开机时会亮灯一秒后熄灭
void Led_SysStart(void);

//慢闪模式4秒闪烁一次
void Led_SlowFlashMode(void);

//快闪模式1秒闪烁一次
void Led_FastFlashMode(void);
	

#endif /*__APP_LED_H__*/
