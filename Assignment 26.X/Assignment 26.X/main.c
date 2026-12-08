
#include <xc.h>
#include "ssd.h"
#include "digital_keypad.h"

#pragma config WDTE = OFF

void main(void)
{    
     init_ssd();
     init_digital_keypad();
     unsigned int count = 0;
    unsigned int delay = 0;

    unsigned char ssd[4];

    unsigned char digit[] =
    {
        ZERO, ONE, TWO, THREE, FOUR,
        FIVE, SIX, SEVEN, EIGHT, NINE
    };
   unsigned int key;
    count = count *10 + eeprom_read(0x00);
    count = count *10 + eeprom_read(0x01);
    count = count *10 + eeprom_read(0x02);
    count = count *10 + eeprom_read(0x03);
    while(1)
    {
        if(delay++==100){
            delay=0;
            if(count++ >9999)
                count = 0;
        }
        key = read_digital_keypad(STATE);
        
        if(key==SW2){
            eeprom_write(0x00,count / 1000);
            eeprom_write(0x01,(count / 100) % 10);
            eeprom_write(0x02,(count / 10) % 10);
            eeprom_write(0x03,count % 10);
        }

        ssd[0] = digit[count / 1000];
        ssd[1] = digit[(count / 100) % 10];
        ssd[2] = digit[(count / 10) % 10];
        ssd[3] = digit[count % 10];

        display(ssd);
    }
}