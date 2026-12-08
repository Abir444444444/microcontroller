#include <xc.h>

void init_timer0(void)
{
    /* Setting the internal clock source */
    T0CS = 0;
    
    /* Assinging the prescaler to Watchdog Timer */
    PSA = 1;

    TMR0 = 6;
    
    /* The timer interrupt is enabled */
    TMR0IE = 1;
    TMR0IF = 0;
}
void init_timer1(void)
{
    T1CKPS0 = 0;
    T1CKPS1 = 0;

    T1OSCEN = 0;

    TMR1CS = 0;

    TMR1ON = 1;

    TMR1IE = 1;
    TMR1IF = 0;
}
void init_timer2(void)
{

    /* Loading the Pre Load register with 250 */
    PR2 = 250;
    
    /* The timer interrupt is enabled */
    TMR2IE = 1;
       
    /* Switching on the Timer2 */
    TMR2ON = 1;
    TMR2IF = 0;
}
