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

void main()
{
//	UART_Init();
	OLED_Init();			//初始化OLED  
	OLED_Clear();

	OLED_ShowCHinese(0+10,0,0);//中
	OLED_ShowCHinese(18+10,0,1);//景
	OLED_ShowCHinese(36+10,0,2);//园
	OLED_ShowCHinese(54+10,0,3);//电
	OLED_ShowCHinese(72+10,0,4);//子
	OLED_ShowCHinese(90+10,0,5);//科
	
	

	OLED_ShowCHinese(18+10,2,6);//景
	OLED_ShowCHinese(36+10,2,7);//园
	OLED_ShowCHinese(54+10,2,8);//电
	OLED_ShowCHinese(72+10,2,9);//子


	while(1)
  {
	  DHT11_Read(&humity, &temperature);
		sprintf(buf,"H:%u T:%u", (uint)humity, (uint)temperature);
		OLED_ShowString(0,4,buf,16);  
		Delay_xms(1000);
  }
}
