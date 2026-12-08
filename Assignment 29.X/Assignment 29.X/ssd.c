#include <xc.h>
#include "ssd.h"

void init_ssd(void)
{
    /* Seeting the SSD data line as Output */

    TRISD = 0x00;          // PORTD -> Segment outputs
    PORTD = 0x00;

    TRISA &= 0xC3;         // RA2-RA5 Output
    PORTA &= 0xC3;         // All SSDs OFF

}

void display(unsigned char data[])
{
    unsigned char digit;
    
    for (digit = 0; digit < MAX_SSD_CNT; digit++)
    {
        SSD_CONTROL_PORT = (unsigned char)((SSD_CONTROL_PORT & 0xC3) | (0x04 << digit));
        SSD_DATA_PORT = data[digit];
        
       for (unsigned long int wait = 400; wait--; );
    }
}
