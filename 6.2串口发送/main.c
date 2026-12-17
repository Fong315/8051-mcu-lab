#include "reg52.h"
#include <intrins.h>

typedef unsigned char uchar;
typedef unsigned int uint;

uint count = 0;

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
//			SBUF = 'a' + count;
//			while(TI == 0);
//			TI = 0;
			UART_Send_Byte('a' + count);
		}
		
//			SBUF = '\n';
//			while(TI == 0); //while(!TI);
//			TI = 0;
		UART_Send_Byte('\n');
		UART_Send_Byte('\n');
		UART_Send_Str("i am Fong315!\r\n");
  }
}

/*****************
串口的中断处理函数
*****************/
void UART_Routine(void) interrupt 4
{
	
}	
