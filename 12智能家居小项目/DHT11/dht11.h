#ifndef _DHT11_H_
#define _DHT11_H_
//#include "main.h"

unsigned char DHT11_Start(void);
unsigned char DHT11_Read(unsigned char * humi, unsigned char * temp );

#endif