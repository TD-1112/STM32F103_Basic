#include "uart.h"
#include "math.h"

void led_debug(void);
void delay_ms(uint16_t time);
void on(void);
void off(void);

uint8_t data[4] = {0x00, 0x11, 0x22,0x33};
int main()
{
    led_debug();
    USART1_Init(9600);
    off();
		uint16_t a  = 10;
		uint16_t b  = 15;
		uint16_t value =  math.u16_t.max(a,b);
		USART1_Send_U16(value);
    while(1)
    {

    }
}

void led_debug(void)
{
	RCC->APB2ENR |= RCC_APB2ENR_IOPCEN ; // Enable clock for gpioc 
	 
	GPIOC->CRH |= GPIO_CRH_MODE13; // mode push-pull 50Mhz
}

void on(void)
{
	GPIOC->ODR &= ~GPIO_Pin_13;
}

void off(void)
{
	GPIOC->ODR |= GPIO_Pin_13;
	
}
void delay_ms(uint16_t time)
{
	volatile uint16_t i ,j ;
	for(i = 0; i < time ; i ++)
	{
		for(j = 0;  j < 0x2aff ; j++)
		{
			
		}
	}
}