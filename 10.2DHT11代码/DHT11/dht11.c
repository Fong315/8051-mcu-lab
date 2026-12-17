#include "dht11.h"
#include "main.h"
#include "delay.h"

void DHT11_Start(void)
{
	DHT11_IO = 0;
	Delay_xms(20);
	DHT11_IO = 1;
	Delay30us();
	while(!DHT11_IO);
	while(DHT11_IO);	
}

void DHT11_Read(unsigned char * humi, unsigned char * temp )
{
	unsigned char dht_buf[5] = {0};
	unsigned char	x,y,data_bit,data_byte;
	DHT11_Start();
	for(x=0; x<5; x++)
	{
		for(y=0; y<8; y++)
		{
			while(!DHT11_IO);
			Delay30us();
			if(1 == DHT11_IO)
			{
				data_bit = 1;
				while(DHT11_IO);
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
	
}