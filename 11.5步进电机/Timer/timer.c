#include "timer.h"
#include "reg52.h"

void Timer0_Init(void)
{
	TMOD &= 0xF0; //低四位清0  保留高四位
	TMOD |=0x01;
	TH0 = 0XFE;
	TL0 = 0X33;//0xFE33;  0.5ms
	TF0 = 0;
	ET0 = 1;
	EA = 1;
	TR0 = 1;
}