#include <xc.h>

extern unsigned char min,sec;
void __interrupt() isr(void)
{
    static unsigned int count = 0;
    
    if (TMR2IF == 1){
        if (++count == 1250){
            if(sec>0)
              sec--;
            if(min !=0 && sec == 0){
                min--;
                sec = 59;
            }
            count = 0;
        }
        TMR2IF = 0;  
    }
}