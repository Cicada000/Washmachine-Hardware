#ifndef __CONTROL_H__
#define __CONTROL_H__

#include "stm32f10x.h"                  // Device header
#include "usart.h"
#include "systerm.h"
#include "app_led.h"
#include "command.h"
#include "circular_queue.h"
#include "iwdg.h"
#include <string.h> 


#define CMD_DEALY 500 //指令发送的间隔(ms)

typedef struct 
{
	uint8_t work_mode;	//此位用于控制当前运行模式,0:转运模式 1:诱骗工作模式
	uint8_t cal;		//校验位
	uint8_t debug;		//是否开启调试
	uint8_t run_time;	//记录运行的时间，用于判断是否超时
	uint8_t statusreportflag;	//状态上报标志位，一旦置1就会触发机器状态的上报
	uint8_t rx_flag;	//一帧数据接收完整置1
	uint8_t re_time[2];	//剩余时间 [0]为新接收到的数据,[1]为校验通过的数据
	uint8_t wash_mode[2];	//洗衣街的模式 [0]为新接收到的数据,[1]为校验通过的数据
	
	
}UDCO_Handle_t;

typedef enum
{
	FAIL = 0,
	PASS = !FAIL
}Cal_Res;



extern UDCO_Handle_t UDCO;

void Systerm_Init(void);
void App_Start(void);

#endif /*__CONTROL_H__*/
