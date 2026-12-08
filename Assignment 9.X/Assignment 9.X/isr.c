#include <xc.h>
#include "main.h"

extern unsigned char hr,min,sec,flag;


void __interrupt() isr(void)
{
    if(TMR0IF)
    {
        static unsigned int count =0;
        TMR0 = TMR0+6+2;
         count++;
        if(count == 10000){
            flag^=1;
        }
        if(count == 20000){
            LED1 =!LED1;
            sec++;
            flag ^= 1;
            count = 0;
        }
        TMR0IF = 0;
    }
}