#include "systerm.h"


volatile static uint32_t tick_count = 0;  // 计时变量

static uint32_t start_time[SYS_TIMER_NUM] ={0};//计时器数量


// SysTick 初始化，每 1ms 触发一次中断
void SysTick_Init(void) {
	
	/*设置优先级*/
    NVIC_SetPriority(SysTick_IRQn, 4);// 抢占优先级设置为1且子优先级为0，
	
    SystemCoreClockUpdate();  // 更新时钟
    SysTick_Config(SystemCoreClock / 1000);  // 配置 1ms 中断
}

// 获取当前时间（单位：ms）
uint32_t SysTick_GetCount(void) {
    return tick_count;
}

//等待时间
Time_State Wait_ms(uint8_t timer, uint32_t time)
{
    // 记录开始时间
    if (start_time[timer] == 0) {
        start_time[timer] = tick_count;
    }

    // 如果经过了指定的时间，返回 READY，否则返回 WAITING
    if ((uint32_t)(tick_count - start_time[timer]) >= time) {
        start_time[timer] = 0;  // 重置开始时间
        return READY;    // 等待时间到达，返回 READY
    }

    return WAITING;  // 还未达到时间，返回 WAITING
}

//延时(死等)
void Delay_ms(uint32_t ms)
{
    volatile uint32_t count;
    while(ms--)
    {
        count = DELAY_COUNT_PER_MS;
        while(count--)
        {
            /* This inner loop is a simple delay. Do not optimize out! */
            __asm("nop");
        }
    }
}	



//系统时钟中断函数
void SysTick_Handler(void)
{
    tick_count++;  // 每 1ms 递增
}

