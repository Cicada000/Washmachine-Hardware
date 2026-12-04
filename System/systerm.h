
#ifndef __SYSTERM_H__
#define __SYSTERM_H__

#include "stm32f10x.h"                  // Device header
#include <stdbool.h>
#include <stdio.h>

#define DELAY_COUNT_PER_MS 7200UL

typedef enum
{
	WAITING = 0,
	READY = !WAITING
}Time_State;


//定时器 使用时一点要记得全局搜索，以免重复使用！
enum
{
	SYS_TIMER0 = 0,
	SYS_TIMER1,
	SYS_TIMER2,
	SYS_TIMER3,
	SYS_TIMER4,
	SYS_TIMER5,
	SYS_TIMER6,
	SYS_TIMER7,
	SYS_TIMER8,
	SYS_TIMER9,
	SYS_TIMER_NUM
};


void SysTick_Init(void);
uint32_t SysTick_GetCount(void);
Time_State Wait_ms(uint8_t timer, uint32_t time);
void Delay_ms(uint32_t ms);



#endif /*__SYSTERM_H__ */

