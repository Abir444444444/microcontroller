#include <xc.h>
#include "main.h"

extern unsigned char timer_cycle;
extern unsigned char duty_cycle;

void __interrupt() isr(void)
{
    if(TMR0IF)
    {
        TMR0 = TMR0 + 8;

        timer_cycle++;

        if(timer_cycle >= PERIOD)
            timer_cycle = 0;
        if(timer_cycle < duty_cycle) { 
            LED1 = 1; 
        } 
        else { 
            LED1 = 0; 
        }

        TMR0IF = 0;
    }
}