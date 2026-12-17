#include "reg52.h"
#include <intrins.h>
#include "delay.h"
#include "main.h"
#include "uart.h"
#include <string.h>

char recv;
char esp_recv_buf[2] = {0};
char esp_flag = 1;
void main()
{
	Delay_xms(1000); //打开串口之前，加一个延时，滤掉8266上电TX引脚的数据，
	//这个地方 Delay_xms(1000); 一开始讲课忘了加了
	//你们自己加上，不然不稳定
	UART_Init();
	do
	{
		UART_Send_Str("AT+CWMODE=3\r\n");
		Delay_xms(500);
	}while(esp_flag);
	esp_flag = 1;
	
	do
	{
		UART_Send_Str("AT+CWJAP=\"YOUR_SSID\",\"YOUR_PASSWORD\"\r\n");
		Delay_xms(1000);
	}while(esp_flag);	
	esp_flag = 1;
	
	do
	{
		UART_Send_Str("AT+CIPSTART=\"TCP\",\"192.0.2.1\",5132\r\n");
		Delay_xms(1000);
	}while(esp_flag);	
	esp_flag = 1;
	
	do
	{
		UART_Send_Str("AT+CIPSEND=4\r\n");
		Delay_xms(500);
	}while(esp_flag);		
		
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

		if(recv == 'O')
		{
			memset(esp_recv_buf,'\0',2);
			esp_recv_buf[0] = recv;
		}
		else
		{
			esp_recv_buf[1] = recv;	
		}
		
		if(esp_recv_buf[0] == 'O' && esp_recv_buf[1] == 'K')
		{
			esp_flag = 0;
			memset(esp_recv_buf,'\0',2);
		}
	}

}
