#include "led.h"

 
void Led_Init(void)
{
	
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	
															
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;					
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;				
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		
	
	GPIO_Init(GPIOA, &GPIO_InitStructure);		
	
}


void Led_SetBits(uint8_t bit)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_12,(BitAction)bit);
}


void Led_Toggle(void)
{
	if(GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_12)) 
	{
        GPIO_ResetBits(GPIOA, GPIO_Pin_12); 
    } 
	else 
	{
        GPIO_SetBits(GPIOA, GPIO_Pin_12);    
    }
}
