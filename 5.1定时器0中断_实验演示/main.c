#include "reg52.h"
#include <intrins.h>

typedef unsigned char uchar;
typedef unsigned int uint;

uint tim_count = 0;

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
	TMOD &= 0xF0; //TMOD低四位清零
	TMOD |= 0x01;	//定时器0配置成工作模式1
	TL0 = 0x00;			
	TH0 = 0xDC;		//装载计数初值0xDC00  10ms触发一次中断
	TF0 = 0;			//标志位清零
	TR0 = 1;			//开始运行定时器	
	
	ET0=1;				//允许定时器中断	
	EA=1;					//总中断打开
	while(1)
  {
		Delay_xms(1000);
  }
}

/*****************
定时器0的中断处理函数
*****************/
void Timer0_Routine(void)  interrupt 1  
{
	TL0 = 0x00;
	TH0 = 0xDC;    //重装初值
	tim_count++;   //定时器中断每触发一次，count值+1
	tim_count = tim_count%100;  //让count值在0-99之间变化
	if(0 == tim_count)
	{
			LED1 = ~LED1;   //count每计数100次，改变一下灯的状态  		                
			LED2 = ~LED2;   //10ms*100 = 1000ms = 1s  每隔一秒灯的状态改变一次
	}                   
}