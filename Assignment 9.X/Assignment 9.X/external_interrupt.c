#include <xc.h>
#include "external_interrupt.h"

 void init_timer0(void)
{
    T0CS = 0;       // Timer0 clock source = instruction clock

    TMR0 = 6;
    PSA = 1;

    TMR0IF = 0;
    TMR0IE = 1;
}
