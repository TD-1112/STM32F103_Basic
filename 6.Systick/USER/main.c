#include "SysTick.h"
#include "debug.h"

uint8_t time_den_do = 15;
uint8_t mode = 0 ;

/*
Cho 3 led màu xanh, do, vàng…. N?i v?i A0, A1, A2, gi? l?p chuong trình lap 
trình cho dèn giao thông. Biet rang dèn do sáng 15s dèn xanh 12s cam 3s  
Su dung 2 led 7thanh 2 digit. 
*/
int main()
{
	systick_init();
	Led_Debug();
	while(1)
	{
		if(flag)
		{
			flag = 0;
			time_den_do --;
			if(time_den_do == 0)
			{
				mode = (mode +1)%3;
				
				switch (mode)
				{
					case 0 :
						//bat den do
						time_den_do = 15;
						break;
					case 1 :
						// bat den xanh
						time_den_do = 12;
						break;
					case 2 :
						// bat den vang
						time_den_do = 3;
						break;
				}				
			}
		}
	}	
}
