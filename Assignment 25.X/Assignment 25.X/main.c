
#include <xc.h>
#include "ssd.h"
#include "digital_keypad.h"

#pragma config WDTE = OFF

void main(void)
{    
     init_ssd();
     init_digital_keypad();
    unsigned int count = 0;
    unsigned char delay = 0;

    unsigned char ssd[4];

    unsigned char digit[] =
    {
        ZERO, ONE, TWO, THREE, FOUR,
        FIVE, SIX, SEVEN, EIGHT, NINE
    };
   unsigned int key;
    while(1)
    {   
      
        key = read_digital_keypad(LEVEL);
        if(key == SW1){
            if(delay++ >= 200){
                count =0;
            }
        }
        else {
            if(delay > 0&& delay < 200){
            
                count++;
                if(count > 9999){
                    count = 0;
                }  
            }
            delay = 0;
        }
        ssd[0] = digit[count / 1000];
        ssd[1] = digit[(count / 100) % 10];
        ssd[2] = digit[(count / 10) % 10];
        ssd[3] = digit[count % 10];

        display(ssd);
        
    }
}