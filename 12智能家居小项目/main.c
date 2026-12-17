#include "reg52.h"
#include <intrins.h>
#include "delay.h"
#include "main.h"
#include "uart.h"
#include "oled.h"
#include "dht11.h"
#include <stdio.h>
#include "timer.h"
#include "key.h"

uchar humity,temperature;
uchar recv;
uchar buf[15] = {0};
uint tim_count = 0;
uchar pwm_count = 0,level = 0 ;
uchar read_dht11_flag = 1;

void main()
{
	Timer0_Init(); //定时器0初始化，10ms触发一次中断
	UART_Init();   //串口初始化

	OLED_Init();			//初始化OLED  
	OLED_Clear();

	OLED_ShowCHinese(0+10,0,0); //智能家居系统
	OLED_ShowCHinese(18+10,0,1);
	OLED_ShowCHinese(36+10,0,2);
	OLED_ShowCHinese(54+10,0,3);
	OLED_ShowCHinese(72+10,0,4);
	OLED_ShowCHinese(90+10,0,5);
	
	while(1)
  {		
	  if(read_dht11_flag)
		{
			read_dht11_flag = 0;
			if(1 == DHT11_Read(&humity, &temperature))
			{
				//OLED_ShowString(0,4,"DHT11 Error",16);  //温湿度检测失败	
			}
			else
			{
				sprintf(buf,"H:%u%% T:%uC", (uint)humity, (uint)temperature);
				UART_Send_Str(buf);    //串口发送温湿度数据
				UART_Send_Str("\r\n");	//串口打印换行		 	
				OLED_ShowString(0,4,buf,16);		 //屏幕显示温湿度数据	
			}		
		}
	
		if(SUN == 0)  //光强检测
		{
			LED4 = 1;
		}
		else
		{
			LED4 = 0;		
		}
	
		OLED_ShowString(0,2,"Fan Speed:",16);	//屏幕显示风扇速度	
		OLED_ShowNum(80,2,level,2,16);

  }
}

void Timer0_Routine(void)  interrupt 1  //定时器1中断触发函数
{
	TH0 = 0XDC;
	TL0 = 0X00;//0xDC00;  10ms出发一次中断
	pwm_count++;
	pwm_count = pwm_count%10; //电机PWM占空比控制标志位
	
	if(pwm_count < level) //根据 和 的关系输出不同占空比的PWM波形，控制电机转速
	{
		PWM_IO = 1;	
	}
	else
	{
		PWM_IO = 0;		
	}
	
	tim_count++;  //温湿度1000ms延时标志位
	tim_count = tim_count%300;	//每隔1000ms采集一次温湿度数据	
	if(0 ==  tim_count)
	 read_dht11_flag = 1;
}

void UART_Routine(void) interrupt 4    //串口中断触发函数
{
	if(1 == RI)
	{
		RI = 0;
		recv = SBUF;
		switch (recv)
		{
			case 0x1:  //串口/蓝牙控灯
				LED2 = 0;
				break;
			case 0x2:
				LED2 = 1;				
				break;
			case 0x3: //串口/蓝牙更改电机转速
				level++;
				if(level > 10)
					level = 10;
				break;
			case 0x4: //串口/蓝牙更改电机转速
				if(level > 0)
					level--;			
				break;	
			default:
				break;
		}	
	}
}	


