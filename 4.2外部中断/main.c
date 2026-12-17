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
	//≥ı ºªØ
  IT0 = 1;   
	EX0 = 1;
  IT1 = 1;   
	EX1 = 1;	
	
	EA = 1;
	while(1)
  {
		//Delay_xms(1000);	
  }
}

void Int0_Routine(void) interrupt 0
{
	Delay_xms(10);
	LED3 = ~LED3;
}

void Int1_Routine(void) interrupt 2
{
	Delay_xms(10);
	LED4 = ~LED4;
}

