#include "dht11.h"
#include "main.h"
#include "delay.h"
#include <intrins.h>

unsigned char DHT11_Start(void)
{
	unsigned char count = 0;
	DHT11_IO = 1;
	Delay30us();	
	DHT11_IO = 0;
	Delay_xms(20);
	DHT11_IO = 1;
	Delay30us();
	while(!DHT11_IO && count < 80)
	{
		_nop_();
		count++;
	}
	if(count >= 80)
		return 1;
	
	count = 0;
	while(DHT11_IO && count < 80)
	{
		_nop_();
		count++;
	}
	if(count >= 80)
		return 1;

	return 0;	
}

unsigned char DHT11_Read(unsigned char * humi, unsigned char * temp )
{
	unsigned char dht_buf[5] = {0};
	unsigned char	x,y,data_bit,data_byte,count = 0;
	if(1 == DHT11_Start())
	{
		return 1;
	}
	for(x=0; x<5; x++)
	{
		for(y=0; y<8; y++)
		{
			while(!DHT11_IO && count < 80)
			{
				_nop_();
				count++;
			}
			if(count >= 80)
				return 1;

			count = 0;
			Delay30us();
			if(1 == DHT11_IO)
			{
				data_bit = 1;
				while(DHT11_IO && count < 80)
				{
					_nop_();
					count++;
				}
				if(count >= 80)
					return 1;

				count = 0;
			}
			else
			{
				data_bit = 0;
			}
			data_byte = data_byte << 1;
			data_byte |= data_bit;
		}	
		dht_buf[x] = data_byte;
	}
	
	if(dht_buf[0] + dht_buf[1] + dht_buf[2] + dht_buf[3] == dht_buf[4])
	{
		*humi = dht_buf[0];
		*temp = dht_buf[2];
	}
	else
	{
		return 1;	
	}
	
	return 0;	
}