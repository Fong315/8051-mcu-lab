#include "dht11.h"
#include "delay.h"
#include "main.h"
#include <intrins.h>

unsigned char DHT11_Start(void)
{
	unsigned char count = 0;
	DHT_IO = 1;
	Delay30us();
	DHT_IO = 0;
	Delay_xms(20); //拉低20ms，主机发送开始信号
	DHT_IO = 1;	
	Delay30us();
	while(!DHT_IO && count<80)
	{
		_nop_();
		count++;
	}
	if(count >= 80) //超时，返回值为1，代表通信失败
		return 1;
	count = 0;
	while(DHT_IO && count<80)
	{
		_nop_();
		count++;
	}
	if(count >= 80)
		return 1; //超时，返回值为1，代表通信失败
	return 0;
}

unsigned char DHT11_Read(unsigned char *humi, unsigned char *temp)
{
	unsigned char dht11_data[5] = {0};
	unsigned char x,y,data_bit,data_byte,count = 0;
	if(1 == DHT11_Start())
		return 1; //超时，返回值为1，代表通信失败
	for(x=0; x<5; x++)
	{
		for(y=0; y<8; y++)
		{
			while(!DHT_IO && count<80)
			{
				_nop_();
				count++;
			}
			if(count >= 80)
				return 1; //超时，返回值为1，代表通信失败
			count = 0;
			Delay30us();
			if(DHT_IO == 1)
			{
				data_bit = 1; 
				while(DHT_IO&& count<80)
				{
					_nop_();
					count++;
				}
				if(count >= 80)
				 return 1; //超时，返回值为1，代表通信失败
			}
			else
			{
				data_bit = 0;
			}
			data_byte = data_byte << 1; //移位，其实for的第一次不需要移位，不过没影响
			data_byte |= data_bit; //把数据给到data_byte的最低位，然后通过移位往前移动
		}
		dht11_data[x] = data_byte; //每个字节的数据给到数组
	}
	
	if(dht11_data[0] + dht11_data[1] + dht11_data[2] + dht11_data[3] == dht11_data[4])//校验和
	{
		*humi = dht11_data[0]; //指针地址解引用，赋值
		*temp = dht11_data[2];
	}
	else
	{
		return 1; //校验和不对，返回值为1，代表通信失败
	}
	return 0;
}