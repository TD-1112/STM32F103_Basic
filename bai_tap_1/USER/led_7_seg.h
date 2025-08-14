#ifndef __LED_7_SEG__
#define __LED_7_SEG__

#include "stm32f10x.h"


#define LED_DONVI GPIO_Pin_12   // PB12 - hàng đơn vị
#define LED_CHUC 	GPIO_Pin_13   // PB13 - hàng chục
#define LED_TRAM	GPIO_Pin_14   // PB14 - hàng trăm
#define LED_NGHIN GPIO_Pin_15   // PB15 - hàng nghìn


void led_Init(void);
void ledcontrol_Init(void);
void display_number(uint16_t number);


#endif