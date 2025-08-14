#ifndef __UART__
#define __UART__

#include "stm32f10x.h"                  // Device header
#include <string.h>

#define TX GPIO_Pin_9
#define RX GPIO_Pin_10

extern uint8_t data_receive[];

uint8_t Compare(const char *str);
void USART1_Init(uint32_t baud_rate);
void USART1_Send_Char(char _chr);
void USART1_Send_String(char *_str);
void USART1_Send_Hex(uint8_t data_hex);
void USART1_Send_Data(uint8_t *data, uint16_t length_of_data);
void USART1_Send_U16(uint16_t number);
void Print_data(void);
uint8_t  Check_state(void);

#endif 
