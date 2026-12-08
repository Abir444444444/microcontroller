#include <xc.h>

extern unsigned char sec,flag,mod_flag,flag1;


void __interrupt() isr(void){
    if(TMR0IF){
        TMR0 = TMR0 + 6 + 2;

        static unsigned int count = 0;

        count++;

        if(count == 10000){
            if(mod_flag == 1){
                // RUN MODE
                flag = !flag;
            }
            else{
                // CONFIG MODE
                flag1 = !flag1;
            }
        }

        if(count == 20000){
            count = 0;

            if(mod_flag == 1){
                // RUN MODE
                sec++;
                flag = !flag;
            }
        }

        TMR0IF = 0;
    }
}

