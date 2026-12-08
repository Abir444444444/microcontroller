#include <xc.h>

extern unsigned char return_time;
extern unsigned char t_sec;
extern unsigned char timer_flag;
void __interrupt() isr(void)
{
    static unsigned int count = 0;
    
    if (TMR2IF == 1){
        if (++count == 1250){
            if(return_time < 5)
               return_time++;
            if(t_sec > 0)
                t_sec--;
            count = 0;
        }
        TMR2IF = 0;  
    }
}