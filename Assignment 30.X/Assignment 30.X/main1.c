/*
 * File:   main.c
 */

#include <xc.h>
#include "uart.h"
#include "digital_keypad.h"

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

static void init_config(void) {
    init_uart(9600);
    
}

void main(void) {
    unsigned char key;
    
    init_config();
    init_digital_keypad();
    while (1) {
         key = read_digital_keypad(STATE);

        if(key == SW1)
        {
            puts("SW1 pressed\r\n");
        }
        else if(key == SW2)
        {
            puts("SW2 pressed\r\n");
        }
        else if(key == SW3)
        {
            puts("SW3 pressed\r\n");
        }
        else if(key == SW4)
        {
            puts("SW4 pressed\r\n");
        }
         
    }
    return;
}
