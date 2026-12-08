#include <xc.h>
#include "main.h"

void __interrupt() isr(void)
{
    static unsigned int count0 = 0,count1 = 0,count2 =0;
    if(TMR0IF == 1){
        TMR0 = TMR0 + 8;
        if (++count0 == 20000)
        {
            count0 = 0;
            
            LED1 = !LED1;
        }
        
        TMR0IF = 0;
    }
    if(TMR1IF == 1){
        TMR1 = TMR1 + 3038;
        if (++count1 == 80)
        {
            count1 = 0;
            
            LED2 = !LED2;
        }
        
        TMR1IF = 0;
    }
        
    if (TMR2IF == 1)
    {
        if (++count2 == 20000)
        {
            count2 = 0;
            
            LED3 = !LED3;
        }
        
        TMR2IF = 0;
    }
}