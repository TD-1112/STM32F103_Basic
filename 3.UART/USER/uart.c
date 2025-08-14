#include "uart.h"


// array data 
uint8_t data_receive[200] ={};
volatile char flag_receive = 0;
volatile int 	cnt_data = 0;

/**
 * @brief Compare two strings
 * 
 * @return uint8_t 1 if equal, 0 if not equal
 */
uint8_t Compare(const char *str)
{
	if(strstr(data_receive,str) != NULL)
	{
		return 1;
	}
	return 0;
}


/**
 * @brief Initialize USART1 with the specified baud rate
 * 
 * @param baud_rate 
 */
void USART1_Init(uint32_t baud_rate)
{
	
	GPIO_InitTypeDef GPIO_init1;
	USART_InitTypeDef USART_init1;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO|RCC_APB2Periph_GPIOA|RCC_APB2Periph_USART1,ENABLE);
	
	GPIO_init1.GPIO_Pin = TX;
	GPIO_init1.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_init1.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_init1);
	
	GPIO_init1.GPIO_Pin = RX;
	GPIO_init1.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_init1.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_init1);
	
	USART_Cmd(USART1, ENABLE);
	USART_init1.USART_BaudRate = baud_rate;
	USART_init1.USART_WordLength =USART_WordLength_8b;
	USART_init1.USART_StopBits = USART_StopBits_1;
	USART_init1.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_init1.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_init1.USART_Parity = USART_Parity_No;
	USART_Init(USART1, &USART_init1);
	
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
	NVIC_EnableIRQ(USART1_IRQn);
}


/**
 * @brief send a single character via USART1
 * 
 * @param _chr 
 */
void USART1_Send_Char(char _chr)
{
		while(!(USART1->SR & USART_SR_TXE))
		{
		}
		USART1->DR = _chr;
}

/**
 * @brief send a string via USART1
 * 
 * @param _str 
 */
void USART1_Send_String(char *_str)
{
	while(*_str)
	{
		while(!(USART1->SR & USART_SR_TXE));
		USART1->DR = *_str++;	
	}
}


/**
 * @brief send a hexadecimal value via USART1
 * 
 * @param data_hex 
 */
void USART1_Send_Hex(uint8_t data_hex)
{
	  uint8_t temp;
	
    temp = data_hex >> 4;
	
    if(temp > 9) 
		{
        temp += 0x37;
    } 
		else 
		{
        temp += 0x30;
    }
		
    USART1_Send_Char(temp);
		
    temp = data_hex & 0x0F;
    if(temp > 9) 
		{
        temp += 0x37;
    } 
		else 
		{
        temp += 0x30;
    }
    USART1_Send_Char(temp);
}

void USART1_Send_U16(uint16_t number)
{
	char buffer[6];
	sprintf(buffer, "%d", number);
	USART1_Send_String(&buffer);
}

/**
 * @brief send and frame data via USART1
 * 
 * @param data 
 * @param length_of_data 
 */
void USART1_Send_Data(uint8_t *data, uint16_t length_of_data)
{
	for(uint16_t i = 0; i < length_of_data ; i++)
	{
			while(!(USART1->SR & USART_SR_TXE)){}
			USART1->DR = *data++;
	}
}

/**
 * @brief interrupt handler for USART1
 * 
 * @note This function is called when a character is received via USART1.
 * It reads the character from the data register and stores it in the data_receive array.
 * When a newline character is received, it sets the flag_receive variable to indicate that a complete message has been received.
 * The function also resets the cnt_data variable to prepare for the next message.
 * 
 * 
 */
void USART1_IRQHandler(void)
{
	if(USART_GetITStatus(USART1,USART_IT_RXNE) != RESET)
	{
		char temp = USART1->DR;
		if (temp != '\n')
		{
			data_receive[cnt_data++] = temp;
		}
		else
		{
			data_receive[cnt_data] = 0;
			flag_receive = 1;
			cnt_data =0;
		}
	}
	USART_ClearITPendingBit(USART1, USART_IT_RXNE);
}

/**
 * @brief print the received data
 * 
 */
void Print_data(void)
{
	USART1_Send_String((char *)data_receive);
}


/**
 * @brief check the state of the received data
 * 
 * @return return 1 if data is received, 0 otherwise
 */
uint8_t Check_state(void)
{
	if (flag_receive)
	{
		flag_receive= 0;
		return 1;
	}
	return 0;
}