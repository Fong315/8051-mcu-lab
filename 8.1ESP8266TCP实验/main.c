#include "reg52.h"
#include <intrins.h>
#include "delay.h"
#include "main.h"
#include "uart.h"
#include <string.h>

char recv;

void main()
{
	Delay_xms(1000); //打开串口之前，加一个延时，滤掉8266上电TX引脚的数据，
	//这个地方 Delay_xms(1000); 一开始讲课忘了加了
	//你们自己加上，不然不稳定
	
	UART_Init();

	UART_Send_Str("AT+CWMODE=3\r\n");
	Delay_xms(500);
	UART_Send_Str("AT+CWJAP=\"YOUR_SSID\",\"YOUR_PASSWORD\"\r\n");
	Delay_xms(6000);
	UART_Send_Str("AT+CIPSTART=\"TCP\",\"192.0.2.1\",5132\r\n");
	Delay_xms(6000);
	UART_Send_Str("AT+CIPSEND=4\r\n");
	Delay_xms(500);	
	UART_Send_Str("qwer\r\n");		
	while(1)
  {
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
	}

}
