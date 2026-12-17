#include "reg52.h"
#include <intrins.h>

typedef unsigned char uchar;
typedef unsigned int uint;

uint count = 0;
uchar recv;

sbit LED1 = P1^0;
sbit LED2 = P1^1;
sbit LED3 = P1^2;
sbit LED4 = P1^3;
sbit BEEP = P1^6;
sbit JDQ1 = P2^0;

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

void UART_Send_Byte(uchar send_byte)
{
	SBUF = send_byte;
	while(TI == 0);
	TI = 0;
}

void UART_Send_Str(uchar *send_str)
{
	while(*send_str != '\0')
	{
		UART_Send_Byte(*send_str++);
	}
}	

void main()
{
	SCON = 0x50;
	PCON &= 0x7F;	
	TMOD &= 0x0f;
	TMOD |= 0x20;	
	TH1 = 0xFD;
	TL1 = 0xFD;
	TR1 = 1;
	ES = 1;	
	EA=1;					//总中断打开
	while(1)
  {
		for(count = 0; count<26; count++)
		{
			UART_Send_Byte('a' + count);
		}
		
		UART_Send_Byte('\n');
		
		UART_Send_Str("i am Fong315!\r\n");
		Delay_xms(1000);
  }
}

/*****************
串口的中断处理函数
*****************/
void UART_Routine(void) interrupt 4
{
	if(1 == RI)
	{
		RI = 0;
		recv = SBUF;
		switch (recv)
		{
			case 0x1:
				LED1 = 0;
				break;
			case 0x2:
				LED2 = 0;				
				break;
			case 0x3:
				LED3 = 0;
				break;
			case 0x4:
				LED4 = 0;				
				break;	
			case 0x5:
				P1 |= 0x0f;			
				break;
			case 0x6:
				BEEP = 0;
				break;
			case 0x7:
				BEEP = 1;				
				break;
			case 0x8:
				JDQ1 = 0;
				break;
			case 0x9:
				JDQ1 = 1;				
				break;			
			default:
				break;
		}	
	}
	
}	
