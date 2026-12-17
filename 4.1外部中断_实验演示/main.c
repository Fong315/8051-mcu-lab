#include "reg52.h"
#include <intrins.h>

typedef unsigned char uchar;
typedef unsigned int uint;

sbit LED1 = P1^0;
sbit LED2 = P1^1;


void Delay_xms(uint xms)	//@11.0592MHz
{
	uchar data i, j;
	while(xms)
	{
		_nop_();
		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
    xms--;		
	}
} 
 
void main()
{
  IT0=1;	//配置外部中断0为下降沿触发
	EX0=1; 	//打开外部中断0允许位
	IT1=1;  //配置外部中断1为下降沿触发    
	EX1=1;	//打开外部中断1允许位
	
	EA=1;	  //开总允许中断
	while(1)
  {
		Delay_xms(1000);
  }
}
 
void Int0_Routine(void) interrupt 0   //外部中断0 触发函数    注意是interrupt 0
{
	Delay_xms(10);
	LED1 = ~LED1;
}

void Int1_Routine(void) interrupt 2   //外部中断1 触发函数    注意是interrupt 2
{
	Delay_xms(10);
	LED2 = ~LED2;
}

