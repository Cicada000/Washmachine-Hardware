#include "comm_processor.h"




//洗衣机
void USART1_IRQHandler(void)
{ 
    static uint8_t RxState = 0; // 状态机状态
    static uint8_t count = 0;   // 数据字节计数器
	 
	
    if (USART_GetITStatus(USART_WASHER, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(USART_WASHER, USART_IT_RXNE);
        uint8_t RxData = USART_ReceiveData(USART_WASHER);
        
        /* 工作模式 */
        if (UDCO.work_mode)
        {
            /* 状态机逻辑 */
            switch (RxState)
            {
                case 0:  // 等待帧头第1字节
                    if (RxData == command.washer_response.cmd[0])
                    {
                        RxState = 1;
                    }
                    break;

                case 1:  // 等待帧头第2字节
                    if (RxData == command.washer_response.cmd[1])
                    {
                        RxState = 2;
                    }
                    else
                    {
                        RxState = 0;  // 帧头不匹配，重置状态机
                    }
                    break;

                case 2:  // 等待帧头第3字节
                    if (RxData == command.washer_response.cmd[2])
                    {
                        RxState = 3;  // 帧头匹配，进入数据接收状态
                    }
                    else
                    {
                        RxState = 0;  // 帧头不匹配，重置状态机
                    }
                    break;

                case 3:  // 接收数据帧
                    if (count < 6)  // 假设数据帧总长度为8字节（不包括帧头和帧尾）
                    {
						if (count == 0)  // 第4字节
                        {
                            UDCO.wash_mode[0] = RxData;  // 提取模式位
                        }
                        else if (count == 3)  // 第7字节
                        {
							UDCO.re_time[0] = RxData;  // 提取时间位
                        }
                        count++;
                    }
                    else
                    {
						if (count == 6)  // 第6字节
                        {
                            UDCO.cal = RxData;  // 提取校验位
							UDCO.rx_flag = 1;   //一帧数据接收完整
                        }
						
						// 数据帧接收完成，重置状态机
                        RxState = 0;
                        count = 0;
                    }
                    break;

                default:
                    RxState = 0;  // 异常情况，重置状态机
                    count = 0;
                    break;
            }
        }
        /* 转运模式 */
        else
        {
            enqueue(&USART_Washer_Queue, RxData);  // 将数据放入队列
        }
    }
}


//云端
void USART3_IRQHandler(void)
{
	static uint8_t RxState = 0;  // 状态机状态
	if (USART_GetITStatus(USART_CLOUD, USART_IT_RXNE) != RESET)
	{
		USART_ClearITPendingBit(USART_CLOUD, USART_IT_RXNE);
		uint8_t RxData = USART_ReceiveData(USART_CLOUD);
		/*工作模式*/
		if(UDCO.work_mode)
		{
			switch (RxState)
			{
				case 0:  // 等待帧头
					if (RxData == command.cloud_ask.cmd[0]) 
					{
						RxState = 1;
					}
					break;

				case 1:  // 等待第二个字节
					if (RxData == command.cloud_ask.cmd[1]) 
					{
						RxState = 2;
					} 
					else 
					{
						RxState = 0;  //不匹配,重置状态机
					}
					break;

				case 2:  // 等待第三个字节
					if (RxData == command.cloud_ask.cmd[2]) 
					{
						USART_Cloud_SendConstArray(command.washer_response.cmd, command.washer_response.len);
					}
					RxState = 0;  // 无论是否匹配，都重置状态机
					break;

				default:
					RxState = 0;  // 处理异常情况
					break;
				
			}

		}
		/*转运模式*/
		else
		{
			//USART_SendByte(USART_WASHER, USART_ReceiveData(USART_CLOUD)); // 转运
			enqueue(&USART_Cloud_Queue,RxData);
			
		}
		
    }
}

//蓝牙
void USART2_IRQHandler(void)
{
    static uint8_t RxState = 0;  // 状态机状态

    if (USART_GetITStatus(USART_BT, USART_IT_RXNE) == SET)
    {
        USART_ClearITPendingBit(USART_BT, USART_IT_RXNE);  // 先清除中断标志
        uint8_t RxData = USART_ReceiveData(USART_BT);  // 读取数据

        /* 状态机逻辑 */
        switch (RxState)
        {
            case 0:  // 等待帧头
                if (RxData == 0xFE && USART_BT_Buffer.rx_flag == 0)
                {
                    RxState = 1;  // 进入接收数据状态
                }
                break;

            case 1:  // 接收数据
                USART_BT_Buffer.data = RxData;
                RxState = 2;
                break;

            case 2:  // 检测帧尾
                if (RxData == 0xFF)
                {
                    USART_BT_Buffer.rx_flag = 1;  // 置位标志
                }
                RxState = 0;  // 无论数据是否匹配，都回到初始状态
                break;

            default:
                RxState = 0;  // 其他情况异常，重置状态机
                break;
        }
    }
}

