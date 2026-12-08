#include <xc.h>
#include "external_interrupt.h"
#include "main.h"
#include "ssds.h"

#pragma config WDTE = OFF

unsigned char count = 0;

static void init_config(void)
{
    LED_DDR = 0;
    LED = 0;        // RB7 output

    init_ext_int();

    GIE = 1;
}

void main(void)
{
    unsigned long i;
    unsigned char ssd[4];

    init_config();
    init_ssd();

    while(1)
    { 
        ssd[0] = ONE;
        ssd[1] = TWO;
        ssd[2] = THREE;
        ssd[3] = FOUR;
        display(ssd);
        if(count < 5)
        {
            LED = !LED;

            for(i = 100000; i--;);

            count++;

        }
        else
        {
            SLEEP();
        }
    }
    return;
}