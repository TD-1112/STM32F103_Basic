#include "stm32f10x.h"                  // Device header
#include "debug.h"
#include "button.h"


int main()
{
	systick_init();
	Led_Debug();
	Button_Init();
	off();
	while(1)
	{
		if(Button_Read(BUTTON_1) == 0)
			
		{
			on();
		}
		else 
		{
			off();
		}
		
	}
}