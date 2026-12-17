#include "key.h"
#include "delay.h"
#include "main.h"

unsigned char Key_Scan(void)
{
	if(0 == KEY1)
	{
		Delay_xms(20);
		while(0 == KEY1);//while(1);松手检查
		Delay_xms(20);	
		return 1;
	}

	if(0 == KEY2)
	{
		Delay_xms(20);
		while(0 == KEY2);//while(1);松手检查
		Delay_xms(20);
		return 2;		
	}	

	return 0;
}