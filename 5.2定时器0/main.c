#include "reg52.h"
#include <intrins.h>
 
sbit LED1 = P1^0;
sbit LED2 = P1^1;
sbit LED3 = P1^2;
sbit LED4 = P1^3;
 
//sbit KEY1 = P3^2;
//sbit KEY2 = P3^3;

//sbit SUN = P3^7;

typedef unsigned char uchar;
typedef unsigned int uint;

uint tim_count = 0;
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
	//初始化
	//TMOD = 0x01;
	TMOD &= 0xF0; //低四位清0  保留高四位
	TMOD |=0x01;
	TH0 = 0XDC;
	TL0 = 0X00;//0xDC00;
	TF0 = 0;
	ET0 = 1;
	EA = 1;
	TR0 = 1;
	while(1)
  {
		Delay_xms(1000);	
  }
}

void Timer0_Routine(void)  interrupt 1
{
	TH0 = 0XDC;
	TL0 = 0X00;//0xDC00;
	tim_count++;
//	if(tim_count > 100)
//	{
//		LED3 = ~LED3;
//		tim_count = 0;
//	}
	tim_count = tim_count%100;
	if(0 ==  tim_count)
		LED4 = ~LED4;
}

