#include "app_led.h"


//系统开机时会亮灯一秒后熄灭
void Led_SysStart(void)
{
	Led_SetBits(0);
	Delay_ms(1000);
	Led_SetBits(1);
	
}


//转运模式时4秒闪烁一次
void Led_SlowFlashMode(void)
{
	static uint8_t led_flag = 0;
	if(Wait_ms(SYS_TIMER2,5*1000) == READY)
	{
		led_flag = 1;
	}
	if(led_flag)
	{
		Led_SetBits(0);
		if(Wait_ms(SYS_TIMER3,1*1000) == READY)
		{
			Led_SetBits(1);
			led_flag = 0;
		}	
	}
}


//转运模式时1秒闪烁一次
void Led_FastFlashMode(void)
{
	static uint8_t led = 0;
	if(Wait_ms(SYS_TIMER4,1*1000) == READY)
	{
		led=~led;
		Led_SetBits(led);
		
	}
}











