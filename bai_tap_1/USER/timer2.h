#ifndef __TIMER2__
#define __TIMER2__

#include "stm32f10x.h"


void Timer2_Init(void);
void TIM2_IRQHandler(void);
uint32_t millis(void);
void Delay_ms(uint32_t ms);


#endif