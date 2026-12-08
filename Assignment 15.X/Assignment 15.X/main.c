#include <xc.h>
#include "ssd.h"

#pragma config WDTE = OFF

void main(void)
{
    unsigned char count = 0;
    unsigned int delay = 0;

    unsigned char ssd[4];
    unsigned char digit[] ={ZERO, ONE, TWO, THREE,FOUR, FIVE, SIX, SEVEN,EIGHT, NINE, SPACE, SPACE};
 
    init_config();

    while(1)
    {
        if(++delay == 500)
        {
            delay = 0;

            if(count++>10)
                count=0;

        }

        ssd[0] = digit[count%12];
        ssd[1] = digit[(count + 1)%12];
        ssd[2] = digit[(count + 2)%12];
        ssd[3] = digit[(count + 3)%12];

        display(ssd);
       
    }
}