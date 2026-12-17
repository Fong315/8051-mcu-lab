#include "reg52.h"
#include <intrins.h>

sbit LED1 = P1^0;
sbit LED2 = P1^1;
sbit LED3 = P1^2;
sbit LED4 = P1^3;

int i;

void Delay1000ms(void)	//@11.0592MHz
{
	unsigned char data i, j, k;

	_nop_();
	i = 8;
	j = 1;
	k = 243;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}


void main()
{
	while(1)
	{
//		P1 = 0xfe; //11111110
//		Delay1000ms();
//		P1 = 0xfd; //11111101
//		Delay1000ms();
//		P1 = 0xfb; //11111011	
//		Delay1000ms();		
//		P1 = 0xf7; //11110111
//		Delay1000ms();	

//			P1 = 0xff;
//			Delay1000ms();
//			for(i=0; i<4; i++)
//			{
//				P1 = P1 << 1;
//				Delay1000ms();
//			}
		
//		LED1 = 0;
//		LED3 = 0;
//		Delay1000ms();
//		LED1 = 1;
//		LED3 = 1;
//		Delay1000ms();	

		LED2 = ~LED2;
		LED4 = ~LED4;
		Delay1000ms();
	}
}