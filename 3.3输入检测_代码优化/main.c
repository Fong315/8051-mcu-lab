#include "reg52.h"
#include <intrins.h>
 
sbit LED1 = P1^0;
sbit LED2 = P1^1;
sbit LED3 = P1^2;
sbit LED4 = P1^3;
 
sbit KEY1 = P3^2;
sbit KEY2 = P3^3;

sbit SUN = P3^7;

typedef unsigned char uchar;
typedef unsigned int uint;

//void Delay20ms(void)	//@11.0592MHz
//{
//	unsigned char data i, j;

//	i = 36;
//	j = 217;
//	do
//	{
//		while (--j);
//	} while (--i);
//}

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
		//Delay_xms(1000);
		if(0 == KEY1)
		{
		  Delay_xms(20);
			while(0 == KEY1);//while(1);松手检查
		  Delay_xms(20);	
			LED1 = ~LED1;
		}

		if(0 == KEY2)
		{
		  Delay_xms(20);
			while(0 == KEY2);//while(1);松手检查
		  Delay_xms(20);		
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
 
