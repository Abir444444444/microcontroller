#include <xc.h>
#include "digital_keypad.h"


void init_digital_keypad(void)
{
    /* Set Keypad Port as input */
    KEYPAD_PORT_DDR = KEYPAD_PORT_DDR | INPUT_LINES;
}

unsigned char read_digital_keypad(unsigned char mode)
{
    static unsigned char once = 1;
    static unsigned char flag = 0;
    
    if (mode == LEVEL_DETECTION)
    {
        return KEYPAD_PORT & INPUT_LINES;
    }
    else
    {
        if (((KEYPAD_PORT & INPUT_LINES) != ALL_RELEASED) && once )
        {
            once = 0;
            prev_key = KEYPAD_PORT & INPUT_LINES;
            
        }
        else if ((prev_key == KEYPAD_PORT & INPUT_LINES) && flag == 0){
            press_count++;
        }
        else if (press_count < 200 && (KEYPAD_PORT & INPUT_LINES) == ALL_RELEASED)
        {
        
            once = 1;
            return prev_key;
        }
        else if(press_count > 200 && flag == 0 ){
            flag = 1;
            return prev_key | 0x80;
        }
        if(flag == 1 && (KEYPAD_PORT & INPUT_LINES) == ALL_RELEASED){
            flag = 0;
            once = 1;
        }
    }
    
    return ALL_RELEASED;
}

