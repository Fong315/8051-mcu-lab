#include "reg52.h"
#include <intrins.h>

typedef  unsigned char uchar; //类型别名
typedef  unsigned int  uint; //类型别名

sbit LED1 = P1^0;
sbit LED2 = P1^1;
sbit LED3 = P1^2;
sbit LED4 = P1^3;

sbit KEY1 = P3^2;
sbit KEY2 = P3^3;

sbit SUN = P3^7;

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
	while(1)
	{
		if(0 == KEY1)
		{
			Delay_xms(20);
			while(0 == KEY1);
			Delay_xms(20);
			LED1 = ~LED1;
		}

		if(0 == KEY2)
		{
			Delay_xms(20);
			while(0 == KEY2);
			Delay_xms(20);
			LED2 = ~LED2;
		}
		
		if(0 == SUN)
		{
			LED3 = 1;
		}
		else
		{
			LED3 = 0;		
		}

	}
}