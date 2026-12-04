#ifndef __LED_H__
#define __LED_H__

#include "stm32f10x.h"                  // Device header

void Led_Init(void);
void Led_SetBits(uint8_t bit);
void Led_Toggle(void);


#endif /*__LED_H__*/
