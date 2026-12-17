#ifndef _DHT11_H_
#define _DHT11_H_
//#include "main.h"

void DHT11_Start(void);
void DHT11_Read(unsigned char * humi, unsigned char * temp );

#endif