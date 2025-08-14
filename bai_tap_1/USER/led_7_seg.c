#include "led_7_seg.h"

static unsigned int NUM[]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90};

void led_Init(void)
{
	
	GPIO_InitTypeDef led_init;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	
	led_init.GPIO_Mode = GPIO_Mode_Out_PP;
	led_init.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|
											GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;
	led_init.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA,&led_init);
	
	GPIOA->ODR = 0XFF;
}

void ledcontrol_Init(void){
	GPIO_InitTypeDef button_init;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	
	button_init.GPIO_Mode = GPIO_Mode_Out_PP;
	button_init.GPIO_Pin = LED_NGHIN|LED_TRAM|LED_CHUC|LED_DONVI;
	button_init.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOB,&button_init);
	GPIOB->ODR = 0xffff;
}

void display_number(uint16_t number) 
{
    uint8_t donvi, chuc, tram, nghin;
    
    if(number < 10) 
    {
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_DONVI);
        GPIOA->ODR = NUM[number];
        Delay_ms(1);
    }
    else if(number < 100) 
    {
        chuc = number / 10;
        donvi = number % 10;
        
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_CHUC);
        GPIOA->ODR = NUM[chuc];
        Delay_ms(1);
        
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_DONVI);
        GPIOA->ODR = NUM[donvi];
        Delay_ms(1);
    }
    else if(number < 1000)
    {
        tram = number / 100;
        chuc = (number % 100) / 10;
        donvi = number % 10;
        
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_TRAM);
        GPIOA->ODR = NUM[tram];
        Delay_ms(1);
        
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_CHUC);
        GPIOA->ODR = NUM[chuc];
        Delay_ms(1);
        
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_DONVI);
        GPIOA->ODR = NUM[donvi];
        Delay_ms(1);
    }
    else if(number < 10000)
    {
        nghin = number / 1000;
        tram = (number % 1000) / 100;
        chuc = (number % 100) / 10;
        donvi = number % 10;
        
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_NGHIN);
        GPIOA->ODR = NUM[nghin];
        Delay_ms(1);
        
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_TRAM);
        GPIOA->ODR = NUM[tram];
        Delay_ms(1);
        
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_CHUC);
        GPIOA->ODR = NUM[chuc];
        Delay_ms(1);
        
        GPIO_ResetBits(GPIOB, LED_NGHIN | LED_TRAM | LED_CHUC | LED_DONVI);
        GPIO_SetBits(GPIOB, LED_DONVI);
        GPIOA->ODR = NUM[donvi];
        Delay_ms(1);
    }
}
