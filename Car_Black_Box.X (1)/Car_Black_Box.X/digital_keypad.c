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
    static unsigned char press_count = 0;
    static unsigned char prev_key = ALL_RELEASED;

    unsigned char current_key;

    current_key = KEYPAD_PORT & INPUT_LINES;

    /* =========================================
       LEVEL DETECTION
       ========================================= */
    if (mode == LEVEL_DETECTION)
    {
        return current_key;
    }

    /* =========================================
       KEY PRESSED
       ========================================= */
    if (current_key != ALL_RELEASED)
    {
        /* New key press */
        if (once == 1)
        {
            once = 0;
            flag = 0;
            press_count = 1;

            prev_key = current_key;
        }

        /* Same key is continuously pressed */
        else if (current_key == prev_key)
        {
            if (press_count < 20)
            {
                press_count++;
            }

            /* Long press */
            if (press_count >= 20 && flag == 0)
            {
                flag = 1;

                return prev_key | 0x80;
            }
        }
    }

    /* KEY RELEASED */
    else{
        /* Short press */
        if (once == 0 && flag == 0)
        {
            once = 1;
            press_count = 0;

            current_key = prev_key;

            prev_key = ALL_RELEASED;

            return current_key;
        }

        /* Long press release */
        else if (once == 0 && flag == 1)
        {
            flag = 0;
            once = 1;

            press_count = 0;
            prev_key = ALL_RELEASED;
        }
    }

    return ALL_RELEASED;
}