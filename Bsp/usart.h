#ifndef __USART_H__
#define __USART_H__

#include "stm32f10x.h"    // Device header
#include <stdio.h>
#include <stdarg.h>
#include "circular_queue.h"

// USART definitions for different modules
#define USART_WASHER USART1	
#define USART_CLOUD  USART3	
#define USART_BT     USART2

typedef struct {
    USART_TypeDef* USARTx;
    GPIO_TypeDef* GPIOx;
    uint16_t TX_Pin;
    uint16_t RX_Pin;
    uint32_t RCC_APBPeriph_USART;
    uint32_t RCC_APBPeriph_GPIO;
    uint8_t IRQn;
    uint32_t BaudRate;  // 每个串口单独的波特率

    // 新增的NVIC配置项：抢占优先级和响应优先级
    uint8_t NVIC_PreemptionPriority;
    uint8_t NVIC_SubPriority;
} USART_Config_t;

// 蓝牙的缓存
typedef struct {
    uint8_t data;
    uint8_t rx_flag;
} USART_BT_Buffer_t;
 
extern USART_BT_Buffer_t USART_BT_Buffer;
extern CircularQueue_t USART_Washer_Queue;
extern CircularQueue_t USART_Cloud_Queue;

/***********************************************************/

void USARTx_Init(void);
void USART_SendByte(USART_TypeDef* USARTx, uint8_t Byte);
void USART_SendArray(USART_TypeDef* USARTx, uint8_t *Array, uint16_t Length);
void USART_SendConstArray(USART_TypeDef* USARTx, const uint8_t *Array, uint16_t Length);
void BT_Printf(char *format, ...);
uint8_t USART_BT_GetFlag(void);

// 直接发送单字节的内联函数
__INLINE void USART_Washer_SendByte(uint8_t Byte)
{
    USART_SendByte(USART_WASHER, Byte);
}

__INLINE void USART_Cloud_SendByte(uint8_t Byte)
{	
    USART_SendByte(USART_CLOUD, Byte);
}

#define USART_Washer_SendConstArray(Array,Length) USART_SendConstArray(USART_WASHER, Array, Length);
#define USART_Cloud_SendConstArray(Array,Length) USART_SendConstArray(USART_CLOUD, Array, Length);

#endif /* __USART_H__ */
