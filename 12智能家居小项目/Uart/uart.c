#include "uart.h"
#include "main.h"

//串口发送一个字节
void UART_Send_Byte(uchar send_byte)
{
	SBUF = send_byte;
	while(!TI);
	TI=0;
}

//串口发送字符串
void UART_Send_Str(uchar *send_str)
{	
	while(*send_str != '\0') //判断字符串结束符，如果识别到‘\0',则跳出while，结束发送
	{
		UART_Send_Byte(*send_str++);	//本质是一个字节一个字节的发送，
		//发送完一个字节，地址+1，等待发送下一个字节，直到检测到字符串结束符为止
	}	
} 

void UART_Init(void)
{
	SCON = 0x50; 	//串口配成工作方式1
	PCON &= 0x7F; //波特率不加倍
	TMOD &= 0x0f;	
	TMOD |= 0x20;	//定时器1，模式二，自动重装初值，串口按照一定速率发数据，需要用的定时器
//		PS=1;
//	PT0=0;
	TH1 = 0xFD;	
	TL1 = 0xFD; //@11.0592MH时钟，9600比特率定时器初值
	TR1 = 1; //定时器开始运行   
	ES = 1;  //串口中断打开
	EA=1;					//总中断打开

}