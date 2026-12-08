#include <xc.h>
#include "digital_keypad.h"

extern unsigned char i;

void init_digital_keypad(void)
{
    /* Set Keypad Port as input */
    KEYPAD_PORT_DDR = KEYPAD_PORT_DDR | INPUT_LINES;
}

unsigned char read_digital_keypad(unsigned char mode)
{
    static unsigned char once = 1;
    
    if (mode == LEVEL_DETECTION)
    {
        return KEYPAD_PORT & INPUT_LINES;
    }
    else
    {
        if (((KEYPAD_PORT & INPUT_LINES) != ALL_RELEASED) && once)
        {
            once = 0;
            
            return KEYPAD_PORT & INPUT_LINES;
        }
        else if ((KEYPAD_PORT & INPUT_LINES) == ALL_RELEASED)
        {
            once = 1;
        }
    }
    
    return ALL_RELEASED;
}

void pattern1(){
    if(i < 8)
      PORTD = PORTD <<1 |1;
     else if(i < 16)
        PORTD = PORTD <<1 ;
     else if(i < 24)
        PORTD = PORTD >> 1 | 0x80 ;
     else if(i < 36)
        PORTD = PORTD >> 1 ;
     else{
         i=0;
         return ;
     } 
     i++;
}

void pattern2(){
    if(i < 8)
      PORTD = PORTD <<1 |1;
    else if(i < 16)
        PORTD = PORTD <<1 ;
    else{
         i=0;
         return ;
     }
      i++;         
}
void pattern3(){
      PORTD =~PORTD;
}
void pattern4(){
     PORTD =~PORTD;
}

