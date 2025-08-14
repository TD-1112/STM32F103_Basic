#include "timer2.h"
#include "led_7_seg.h"

int main(void) 
{
    Timer2_Init();
    led_Init();
    ledcontrol_Init();
    
    uint8_t seconds = 0;  // Giây: 0-59
    uint8_t minutes = 0;  // Phút: 0-59
    uint32_t last_time = 0;
    uint16_t display_value;
    
    while(1) 
    {
        // Tạo số 4 chữ số từ phút và giây (mmss)
        display_value = minutes * 100 + seconds;
        
        // Cập nhật liên tục để LED không bị nhấp nháy
        display_number(display_value);
        
        // Kiểm tra đã đủ 1 giây chưa
        if(millis() - last_time >= 1000)  
        {
            last_time = millis();
            seconds++;
            
            if(seconds >= 60)  // Đủ 60 giây
            {
                seconds = 0;
                minutes++;
                if(minutes >= 60)  // Reset khi đạt 60 phút
                {
                    minutes = 0;
                }
            }
        }
    }
}

