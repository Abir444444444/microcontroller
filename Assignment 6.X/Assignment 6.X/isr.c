#include <xc.h>
#include "main.h"

extern unsigned char sec;
extern unsigned char timer_cycle;
void __interrupt() isr(void)
{
    if(TMR0IF){
        TMR0 = TMR0 + 6 + 2;

        static unsigned int count = 0;
        if(count++ == 20000){
            sec++;
            count = 0;
        }
        if(timer_cycle++ == PERIOD)
            timer_cycle = 0 ;
        
        TMR0IF = 0;
    }
}