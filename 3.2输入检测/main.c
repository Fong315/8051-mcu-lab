#include "reg52.h"
//#include <intrins.h>
 
sbit LED1 = P1^0;
sbit LED2 = P1^1;
sbit LED3 = P1^2;
sbit LED4 = P1^3;
 
sbit KEY1 = P3^2;
sbit KEY2 = P3^3;

sbit SUN = P3^7;

void Delay20ms(void)	//@11.0592MHz
{
	unsigned char data i, j;

	i = 36;
	j = 217;
	do
	{
		while (--j);
	} while (--i);
}


void main()
{
  while(1)
  {
		if(KEY1 == 0)
		{
		  Delay20ms();
			while(KEY1 == 0);//while(1);松手检查
		  Delay20ms();		
			LED1 = ~LED1;
		}

		if(KEY2 == 0)
		{
		  Delay20ms();
			while(KEY2 == 0);//while(1);松手检查
		  Delay20ms();		
			LED2 = ~LED2;
		}
		
		if(SUN == 0)
		{
			LED3 = 1;
		}
		else
		{
			LED3 = 0;		
		}
		
  }
 
}
 
