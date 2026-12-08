#include <xc.h>
#include "external_interrupt.h"
#include "ssd.h"
#include "main.h"

#pragma config WDTE = OFF

unsigned char ssd[4];
unsigned char digit[] ={ZERO, ONE, TWO, THREE,FOUR, FIVE, SIX, SEVEN,EIGHT, NINE};
unsigned char hr = 12, min = 0,sec = 0,flag = 0;


void init_config(void){
    LED_ARRAY1_DDR = 0;
    LED1 =0;

    init_timer0();
    PEIE = 1;
    GIE = 1;
}
void main(void)
{
    init_config();
    init_ssd();
    while(1)
    {
        if(sec == 60){
            min++;
            sec = 0;
        }
        if(min == 60){
            hr++;
            min = 0;
        }
        if(hr > 23){
            hr = 0;
        }
        
        ssd[0] = digit[hr/10];
        if(flag)
           ssd[1] = digit[hr%10]|DP;
        else
            ssd[1] = digit[hr%10];
        ssd[2] = digit[min/10];
        ssd[3] = digit[min%10];

        display(ssd);
       
     }
}
