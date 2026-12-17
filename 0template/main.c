#include "reg52.h"
#include <intrins.h>
 
sbit LED1 = P1^0;
sbit LED2 = P1^1;
sbit LED3 = P1^2;
sbit LED4 = P1^3;
 
void Delay1000ms()    //@11.0592MHz
{
  unsigned char data i, j, k;
 
  _nop_();
  i = 8;
  j = 1;
  k = 243;
  do
  {
     do
     {
       while (--k);
     } while (--j);
  } while (--i);
}
 
 
void main()
{
  while(1)
  {
     LED1 = 0;
     LED2 = 1;
     LED3 = 1;
     LED4 = 1; 
     Delay1000ms();
     
     LED1 = 1;
     LED2 = 0;
     LED3 = 1;
     LED4 = 1; 
     Delay1000ms(); 
     
     LED1 = 1;
     LED2 = 1;
     LED3 = 0;
     LED4 = 1; 
     Delay1000ms(); 
 
     LED1 = 1;
     LED2 = 1;
     LED3 = 1;
     LED4 = 0; 
     Delay1000ms(); 
  }
 
}
 
