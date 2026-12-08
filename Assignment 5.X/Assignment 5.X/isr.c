#include <xc.h>
#include "main.h"

extern unsigned char timer_cycle;
void __interrupt() isr(void)
{
    if(TMR0IF)
    {
        TMR0 = TMR0 + 8;

        timer_cycle++;

        if(timer_cycle >= PERIOD)
        {
            timer_cycle = 0;
        }

        TMR0IF = 0;
    }
}