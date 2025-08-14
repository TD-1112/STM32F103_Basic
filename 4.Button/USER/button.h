#ifndef __BUTTON__
#define __BUTTON__

#include "stm32f10x.h"                  // Device header

#define BUTTON_PORT 	GPIOB
#define BUTTON_1 			GPIO_Pin_3 
#define BUTTON_2 			GPIO_Pin_4
#define BUTTON_3			GPIO_Pin_5

void Button_Init(void);
uint32_t Button_Read(uint8_t button);

#endif