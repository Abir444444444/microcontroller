#include <xc.h>
#include "ssd.h"


void init_config(void)
{
    TRISD = 0x00;
    PORTD = 0x00;

    TRISA &= 0xC3;      // RA2-RA5 Output
    PORTA &= 0xC3;
}

void display(unsigned char *ssd)
{
    unsigned char i;

    for(i = 0; i < 4; i++)
    {
        PORTA &= 0xC3;  
        PORTA |= (0x04 << i);        // Disable all SSDs

            PORTD = ssd[i];       // Enable current SSD

        for(unsigned int delay = 500; delay--;);
             // Disable SSD
    }
}