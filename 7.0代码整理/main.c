#include "reg52.h"
#include <intrins.h>
#include "delay.h"
#include "main.h"
#include "uart.h"

uchar recv;

void main()
{
	UART_Init();
	while(1)
  {
		UART_Send_Str("I am Fong315!\r\n");
		Delay_xms(1000);
  }
}
/*****************
串口中断处理函数，接收数据
*****************/
void UART_Routine(void) interrupt 4
{
	if(1 == RI) //判断接收标志位是否为1
	{
		RI = 0;  //RI接收标志位清0
		recv = SBUF;   //接收数据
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
				P1 |= 0x0F;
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
