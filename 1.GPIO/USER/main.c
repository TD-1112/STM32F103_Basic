#include "stm32f10x.h"                  // Device header


void delay(uint16_t time)
{
	volatile uint16_t i , j ;
	for(i = 0; i < time ; i++)
	{
		for(j  = 0 ;  j <0x2AFF ; j++)
		{
		}
	}
}

int main()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	
	GPIO_InitTypeDef GPIO;
	GPIO.GPIO_Mode =GPIO_Mode_Out_PP;
	GPIO.GPIO_Pin = GPIO_Pin_13 ;
	GPIO.GPIO_Speed = GPIO_Speed_50MHz ;
	
	GPIO_Init(GPIOC , &GPIO);
	while(1)
	{
		GPIOC->ODR ^=  GPIO_Pin_13;
		delay(100);
	}
	
}