#include "usart.h"

USART_BT_Buffer_t USART_BT_Buffer;
CircularQueue_t USART_Washer_Queue;
CircularQueue_t USART_Cloud_Queue;

// 缓存区初始化
static void USART_Buffer_Init(void)
{
    initQueue(&USART_Washer_Queue);
    initQueue(&USART_Cloud_Queue);
    USART_BT_Buffer.rx_flag = 0;
}

// USART配置数组，每个串口可以单独设置NVIC抢占优先级和响应优先级
USART_Config_t USART_List[] = 
{
	
    {USART1, GPIOA, GPIO_Pin_9, GPIO_Pin_10, RCC_APB2Periph_USART1, RCC_APB2Periph_GPIOA, USART1_IRQn, 9600, 0, 0},
    
  
    {USART2, GPIOA, GPIO_Pin_2, GPIO_Pin_3, RCC_APB1Periph_USART2, RCC_APB2Periph_GPIOA, USART2_IRQn, 115200, 0, 0},
    
  
    {USART3, GPIOB, GPIO_Pin_10, GPIO_Pin_11, RCC_APB1Periph_USART3, RCC_APB2Periph_GPIOB, USART3_IRQn, 9600, 1, 1},
};

// 配置每个USART端口
void USARTx_Config(USART_Config_t usart)
{
    // 使能GPIO时钟
    RCC_APB2PeriphClockCmd(usart.RCC_APBPeriph_GPIO, ENABLE);
	
    // 使能相应USART的时钟
    if (usart.USARTx == USART1)
        RCC_APB2PeriphClockCmd(usart.RCC_APBPeriph_USART, ENABLE);
    else 
        RCC_APB1PeriphClockCmd(usart.RCC_APBPeriph_USART, ENABLE);
	
    // 初始化TX脚（复用推挽输出）
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Pin = usart.TX_Pin;
    GPIO_Init(usart.GPIOx, &GPIO_InitStruct);
	
    // 初始化RX脚（上拉输入）
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStruct.GPIO_Pin = usart.RX_Pin;
    GPIO_Init(usart.GPIOx, &GPIO_InitStruct);

    // USART参数初始化
    USART_InitTypeDef USART_InitStruct = {0};
    USART_InitStruct.USART_BaudRate = usart.BaudRate;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b; 
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	
    USART_Init(usart.USARTx, &USART_InitStruct);
    USART_Cmd(usart.USARTx, ENABLE);
    USART_ITConfig(usart.USARTx, USART_IT_RXNE, ENABLE);
}

// 配置NVIC，为每个USART设置单独的抢占优先级和响应优先级
void NVIC_Config(void) 
{
    NVIC_InitTypeDef NVIC_InitStruct = {0};
    for (int i = 0; i < sizeof(USART_List)/sizeof(USART_Config_t); i++)
    {
        NVIC_InitStruct.NVIC_IRQChannel = USART_List[i].IRQn;
        NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = USART_List[i].NVIC_PreemptionPriority;
        NVIC_InitStruct.NVIC_IRQChannelSubPriority = USART_List[i].NVIC_SubPriority;
        NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
        NVIC_Init(&NVIC_InitStruct);
    }
}

// 串口初始化函数
void USARTx_Init(void)
{	
    for (int i = 0; i < sizeof(USART_List)/sizeof(USART_Config_t); i++)
    {
        USARTx_Config(USART_List[i]);
    }
    NVIC_Config();
    USART_Buffer_Init();
}

// 发送一个字节
void USART_SendByte(USART_TypeDef* USARTx, uint8_t Byte)
{
    USART_SendData(USARTx, Byte);  // 写入数据寄存器，自动生成发送时序
    while (USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET);  // 等待发送完成
}

// 发送数组
void USART_SendArray(USART_TypeDef* USARTx, uint8_t *Array, uint16_t Length)
{
    while (Length--)
    {
        USART_SendByte(USARTx, *Array++); // 逐字节发送
    }		
}

// 发送常数数组
void USART_SendConstArray(USART_TypeDef* USARTx, const uint8_t *Array, uint16_t Length)
{
    while (Length--)
    {
        USART_SendByte(USARTx, *Array++); // 逐字节发送
    }		
}

// 蓝牙发送字符串（内联函数，仅在此文件内部调用）
static void USART_BT_SendString(char *String)
{
    uint8_t i;
    for (i = 0; String[i] != '\0'; i++)
    {
        USART_SendByte(USART_BT, String[i]);
    }
}

/* 自己封装的printf函数，输出到蓝牙串口 */
void BT_Printf(char *format, ...)
{
    char String[100];  // 字符缓冲区
    va_list arg;
    va_start(arg, format);
    vsprintf(String, format, arg);
    va_end(arg);
    USART_BT_SendString(String);
}

// 获取蓝牙缓冲标志
uint8_t USART_BT_GetFlag(void)
{
    if(USART_BT_Buffer.rx_flag)
    {
        USART_BT_Buffer.rx_flag = 0;
        return 1;
    }
    return 0;
}
