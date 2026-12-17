#include "reg52.h"
#include <intrins.h>
#include "delay.h"
#include "main.h"
#include "uart.h"
#include "oled.h"
#include "dht11.h"
#include <stdio.h>

uchar humity,temperature;
uchar data_buf[10] = {0};
uint time_count = 0;
void main()
{
//	UART_Init();
	OLED_Init();			//初始化OLED  
	OLED_Clear();

	OLED_ShowCHinese(0,0,0); //温湿度检测系统
	OLED_ShowCHinese(18,0,1);
	OLED_ShowCHinese(36,0,2);
	OLED_ShowCHinese(54,0,3);
	OLED_ShowCHinese(72,0,4);
	OLED_ShowCHinese(90,0,5);
	OLED_ShowCHinese(108,0,6);	

	while(1)
  {
		if(time_count == 0)  //每隔1秒读取一次数据,手册要求
		{
			if(0 == DHT11_Read(&humity, &temperature))
			{
				sprintf(data_buf,"H:%u%% T:%uC ", (uint)humity, (uint)temperature);
				OLED_ShowString(0,4,data_buf,16);	//显示数据
			}
			else
			{
				sprintf(data_buf,"DHT11 Error");
				OLED_ShowString(0,4,data_buf,16);	//显示错误		
			}	
		}
		time_count++;
		time_count = time_count%1000;
		Delay_xms(1);	
  }
}
