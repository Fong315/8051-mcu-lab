#include "reg52.h"
#include <intrins.h>
#include "delay.h"
#include "main.h"
#include "uart.h"
#include "oled.h"
#include "dht11.h"
#include <stdio.h>
#include "timer.h"

//uchar recv;
uchar pwm_count = 0,level = 0,key_num;
void main()
{
//	UART_Init();
	Timer0_Init();
	OLED_Init();			//³õÊ¼»¯OLED  
	OLED_Clear();
	OLED_ShowString(26,0,"MotorB Test",16);
	OLED_ShowString(0,2,"Level:",16);
	while(1)
  {
		key_num = Key_Scan();
		
		if(1 == key_num)
		{	
			level++;
			if(level > 10)
				level = 10;
		}

		if(2 == key_num)
		{
			if(level > 0)
			 level--;			
		}	
		
		OLED_ShowNum(48,2,level,2,16);
  }
}

void Timer0_Routine(void)  interrupt 1
{
	TH0 = 0XDC;
	TL0 = 0X00;//0xDC00;  10ms
	pwm_count++;
	pwm_count = pwm_count%10;
	
	if(pwm_count < level)
	{
		PWM_IO = 1;	
	}
	else
	{
		PWM_IO = 0;		
	}
}

