#include "control.h"

UDCO_Handle_t UDCO;

static uint8_t temp;//用于缓存循环队列中的数据

static void SendCommand(const multi_command_t *cmd);
static Cal_Res Washer_VerifyData(void);
static void User_GetState(void);
static void ControlWithDeception(uint8_t timeout);
static void Washer_StateUpdate(void);
static void executeControlCommand(uint8_t mode,uint8_t re_time,const multi_command_t *cmd_block,uint8_t timeout);

void Systerm_Init(void)
{
	
	memset(&UDCO, 0, sizeof(UDCO));
	Command_Init();
	
	SysTick_Init();
	Led_Init();
	USARTx_Init();//包含了3个缓冲区的初始化
	IWDG_Init();//看门狗初始化,复位时间20s
	
	BT_Printf("name:UDCO_000\r\n"						);
	BT_Printf("firmware version:V%.1f\r\n",2.0f			);
	BT_Printf("hardware version:V%.1f\r\n",2.0f			);
	BT_Printf("date:%d-%d-%d\r\n",1999,9,9				);
	
	Led_SysStart();
	
	 /* 检查复位原因是否为独立看门狗复位 */
    if(RCC_GetFlagStatus(RCC_FLAG_IWDGRST))
    {
		
		BT_Printf("abnormal reset!\r\n");
		BT_Printf("abnormal reset!\r\n");
		BT_Printf("abnormal reset!\r\n");
        
        RCC_ClearFlag();//清除复位标志，以便下次复位判断 
    }
	
}

//主函数
void App_Start(void)
{
	
	while(1)
	{
		
		// 重装载看门狗计数器
		IWDG_ReloadCounter();
		/*led慢闪*/
		Led_SlowFlashMode();
		
		if(USART_BT_GetFlag())
		{
			
			/*用户指令处理*/
			switch(USART_BT_Buffer.data)
			{
				case 0xA1:
					executeControlCommand(1,5,&command.washer_wash_1,8);
					break;
				case 0xA2:
					executeControlCommand(2,23,&command.washer_wash_2,28);
					break;
				case 0xA3:
					executeControlCommand(3,33,&command.washer_wash_3,38);
					break;
				case 0xA4:
					executeControlCommand(4,43,&command.washer_wash_4,48);
					break;
				case 0xA5:
					executeControlCommand(5,3,&command.washer_wash_0,5);
					break;
				case 0xB3:
					BT_Printf("Ciallo～(∠*ω< )⌒☆\r\n");
					break;
				default:
					BT_Printf("error\r\n");
					break;
			}
		}
		
		
		/*数据转运
			*UDCO.work_mode = 0时工作，UDCO.work_mode = 1且转运完毕后自动关闭
			*/
			if (dequeue(&USART_Washer_Queue,&temp))
			{
				USART_Cloud_SendByte(temp);
			}
			if (dequeue(&USART_Cloud_Queue,&temp))
			{
				USART_Washer_SendByte(temp);
			}
			
	}
	
	
}


//欺上瞒下控制
static void ControlWithDeception(uint8_t timeout)
{
	
	uint8_t stop_count = 0;
	UDCO.debug = 0;//关闭调试
	UDCO.run_time = 0; //运行时间初始化
	
	while(1)
	{
		
		//重装载看门狗计数器
		IWDG_ReloadCounter();
		/*led快闪*/
		Led_FastFlashMode();
		
		if(USART_BT_GetFlag())
		{
			
			/*用户指令处理*/
			switch(USART_BT_Buffer.data)
			{
				
				case 0xED://停止
					SendCommand(&command.washer_stop);
					BT_Printf("ok, already stopped\r\n");
				case 0xB0://获取状态
					User_GetState();
					BT_Printf("ok\r\n");
					break;
				case 0xB1: //打开调试
					UDCO.debug = 1;
					BT_Printf("ok,debug_on\r\n");
					break;
				case 0xB2: //关闭调试
					UDCO.debug = 0;
					BT_Printf("ok,debug_off\r\n");
					break;
				case 0xFD: //强制停止
					SendCommand(&command.washer_stop);
					UDCO.work_mode = 0;
					BT_Printf("ok,force_stop\r\n");
					break;
				case 0xB3:
					BT_Printf("Ciallo～(∠*ω< )⌒☆\r\n");
					break;
				default:
					BT_Printf("error\r\n");
					break;
			}
		}
		
		/*结束逻辑*/
		if(UDCO.wash_mode[1] == 0 && UDCO.re_time[1] == 0)//只有当模式为0和剩余时间为0的次数，大于等于3次
		{
			stop_count++;
		}
		if(stop_count >= 3 || UDCO.work_mode == 0)//只有当模式为0和剩余时间为0的次数，大于等于3次,诱骗模式停止，进入转运模式 或者  [被强制停止]
		{
			UDCO.work_mode = 0;
			BT_Printf("wash_stop\r\n");
			break;
		}
		
		
		
		/*模拟云端询问*/
		if(Wait_ms(SYS_TIMER0,1000) == READY)//每秒询问一次洗衣机	
		{
			USART_Washer_SendConstArray(command.cloud_ask.cmd,command.cloud_ask.len);
			if(UDCO.debug)
			{
				BT_Printf("[0]m:%d,t:%d\r\n",UDCO.wash_mode[0],UDCO.re_time[0]);
				BT_Printf("[1]m:%d,t:%d\r\n",UDCO.wash_mode[1],UDCO.re_time[1]);
				BT_Printf("[2]rt:%d\r\n",UDCO.run_time);
			}
		}
		
		
		/*状态更新*/
		Washer_StateUpdate();
		
		
		
		/*超时处理*/
		if(Wait_ms(SYS_TIMER1,60*1000) == READY)
		{
			UDCO.run_time++;
			if(UDCO.run_time >= timeout) //如果超时，使用紧急停止措施
			{
				SendCommand(&command.washer_stop);
				UDCO.work_mode = 0;
				BT_Printf("timeout_stop\r\n");
			}
		}
		
		
	}	
}

/******************************************************************************************************************************************************************************/

//用户指令执行
static void executeControlCommand(uint8_t mode,uint8_t re_time,const multi_command_t *cmd_block,uint8_t timeout)
{
		BT_Printf("ok,mode:[%d]\r\n",mode);
					UDCO.work_mode = 1;			//打开工作模式
					UDCO.wash_mode[1] = mode;	
					UDCO.re_time[1] = re_time;
					Delay_ms(500);
					SendCommand(cmd_block);
					ControlWithDeception(timeout);
}


//洗衣机时间和模式更新
static void Washer_StateUpdate(void)
{
	uint8_t res;
	if(UDCO.rx_flag)
	{
		UDCO.rx_flag = 0;
		res = Washer_VerifyData();
		
		if(UDCO.statusreportflag == 1 && res == PASS)   //当用户将statusreportflag置1时，udco会将最新的洗衣机状态数据上传
		{
			BT_Printf("time:%d mode:%d\r\n",UDCO.re_time[1],UDCO.wash_mode[1]);
			UDCO.statusreportflag = 0;
		}
		
	}
	
}

//数据校验
static Cal_Res Washer_VerifyData(void)
{
	uint8_t offset = 0;
	switch(UDCO.wash_mode[0])
	{
		case 0:			
			offset = 0xA7;
			break;
		case 1:
			offset = 0xAD;
			break;
		case 2:
			offset = 0xAC;
			if(UDCO.re_time[0] <= 0xAD)offset++;
			if(UDCO.re_time[0] <= 0x06)offset++;
			break;
		case 3:
			offset = 0xAD;
			if(UDCO.re_time[0] <= 0x14)offset++;
			if(UDCO.re_time[0] <= 0x06)offset++;
			break;
		case 4:
			offset = 0xAE;
			if(UDCO.re_time[0] <= 0x1A)offset++;
			if(UDCO.re_time[0] <= 0x06)offset++;
			break;
		case 5: //免费清洁的偏移较为复杂，因此不做了
			offset = 0xAF;
			break;
		default:
			return FAIL;	
	}
	
	if(UDCO.re_time[0]+offset == UDCO.cal)
	{
		UDCO.re_time[1] = UDCO.re_time[0];
		UDCO.wash_mode[1] = UDCO.wash_mode[0];
		return PASS;
	}
	return FAIL;
}


//获取时间通知
static void User_GetState(void)
{
	UDCO.statusreportflag = 1;
}
	

// 发送命令块
static void SendCommand(const multi_command_t *cmd)
{
    if(cmd == NULL)
        return;
    for (uint8_t i = 0; i < cmd->count; i++) {
        for (uint8_t j = 0; j < cmd->parts[i].send_count; j++) {
            USART_Washer_SendConstArray(cmd->parts[i].part, cmd->parts[i].length);
			Delay_ms(CMD_DEALY);
        }
    }
}


