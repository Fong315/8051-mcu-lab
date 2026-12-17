#include "reg52.h"
#include <intrins.h>
#include "delay.h"
#include "main.h"
#include "uart.h"
#include "oled.h"
#include "dht11.h"
#include <stdio.h>

uchar humity,temperature;
//uchar recv;
uchar buf[15] = {0};
uint tim_count = 0;

void main()
{
//	UART_Init();
	OLED_Init();			//≥ı ºªØOLED  
	OLED_Clear();

	OLED_ShowCHinese(0,0,0);
	OLED_ShowCHinese(18,0,1);
	OLED_ShowCHinese(36,0,2);
	OLED_ShowCHinese(54,0,3);
	OLED_ShowCHinese(72,0,4);
	OLED_ShowCHinese(90,0,5);
	OLED_ShowCHinese(108,0,6);
	
	while(1)
  {
	  if(tim_count == 0)
		{
			if(1 == DHT11_Read(&humity, &temperature))
			{
				//sprintf(buf,"DHT11 Error");
				OLED_ShowString(0,4,"DHT11 Error",16);			
			}
			else
			{
				sprintf(buf,"H:%u%% T:%uC", (uint)humity, (uint)temperature);
				OLED_ShowString(0,4,buf,16);			
			}		
		}
	
		tim_count++;
		tim_count = tim_count%1000;
		Delay_xms(1);
  }
}
