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
#include "step_motor.h"

uchar key_num,dir = 1,step = 0,speed = 1;

void main()
{

	OLED_Init();			//初始化OLED  
	OLED_Clear();
	OLED_ShowString(26,0,"Step Motor",16);
	OLED_ShowString(0,2,"Dir:",16);
	OLED_ShowString(0,4,"Speed:",16);
	OLED_ShowNum(32,2,dir,2,16);  //显示方向 1：正转     0：反转
	OLED_ShowNum(48, 4, speed, 2, 16);	//显示速度1-5档
	while(1)
  {
		key_num = Key_Scan();		//按键检测
		if(1 == key_num)
		{	
			dir = !dir;     //更改方向
			OLED_ShowNum(32,2,dir,2,16);	//显示方向		 
		}
		if(2 == key_num)
		{
			speed = speed%5 + 1;  //更改速度档位
			OLED_ShowNum(48, 4, speed, 2, 16);	  //显示速度档位		
		}	
		
//		OLED_ShowNum(32,2,dir,2,16);	//显示方向		
//		OLED_ShowNum(48, 4, speed, 2, 16);	  //显示速度档位		
		
		step_motor_conctrl(step++, dir);  //步进电机控制函数
		step= step%8;    //步进电机相位控制在0-7之间循环
		Delay_xms(6 - speed);  //延时，控制电机转速快慢
  }
}


