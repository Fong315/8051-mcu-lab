#ifndef _MAIN_H_
#define _MAIN_H_

#include "reg52.h"

typedef unsigned char uchar;
typedef unsigned int uint;

extern uchar recv;

sbit LED1 = P1^0;
sbit LED2 = P1^1;
sbit LED3 = P1^2;
sbit LED4 = P1^3;
sbit BEEP = P1^6;
sbit JDQ1 = P2^0;

sbit KEY1 = P3^2;
sbit KEY2 = P3^3;

sbit IIC_SCL = P1^5;
sbit IIC_SDA = P1^4;

sbit DHT11_IO = P1^2;

sbit PWM_IO = P1^0;

sbit SG_IO = P2^0;

sbit IN1_A = P2^0;
sbit IN2_B = P2^1;
sbit IN3_C = P2^2;
sbit IN4_D = P2^3;

#endif

