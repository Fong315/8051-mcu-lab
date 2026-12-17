#ifndef _DHT11_H_
#define _DHT11_H_

unsigned char DHT11_Start(void);
unsigned char DHT11_Read(unsigned char *humi, unsigned char *temp);

#endif
