#include <xc.h>
#include "ssd.h"
#include "digital_keypad.h"

#pragma config WDTE = OFF

void main(void)
{
    unsigned char count = 0,key;
    unsigned int delay = 0;

    unsigned char ssd[4];
    unsigned char digit[] ={ZERO, ONE, TWO, THREE,FOUR, FIVE, SIX, SEVEN,EIGHT, NINE, SPACE, SPACE};
    unsigned char direction = 0,state = 1;
    init_ssd();
    init_digital_keypad();

    while(1)
    {
        
        key=read_digital_keypad(STATE);
        if(key == SW1){
            direction = 0;
            state=1;
        }
        else if(key ==  SW2){
            direction = 1;
            state=1;
        }
        else if(key == SW3)
            state =!state;     
        if(++delay >= 100)
        {
            delay = 0;

            if(state){
            if(direction == 0){
                count++;
                if(count == 12)
                    count =0;
            }
            else{
                if(count == 0)
                    count =11;
                else
                    count--;

            }
            }
        }

        ssd[0] = digit[count%12];
        ssd[1] = digit[(count + 1)%12];
        ssd[2] = digit[(count + 2)%12];
        ssd[3] = digit[(count + 3)%12];

        display(ssd);
       
     }
}
