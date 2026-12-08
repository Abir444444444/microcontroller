/*
 * File:   main.c
 */

#include <xc.h>
#include "Timer0.h"
#include "main.h"
#include "digital_keypad_1.h"

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

static void init_config(void) {
    LED_ARRAY1 = 0x00;
    LED_ARRAY1_DDR = 0x00;
    
    init_timer0();
    
    /* Enable all the Global Interrupts */
    GIE = 1;
}

unsigned char sec ;
unsigned char timer_cycle = 0;
void main(void) {
    init_config();
    init_digital_keypad();

    static unsigned char duty_cycle = 50;
    unsigned char flag = 0;
    unsigned char key;
    while (1) {
        if(timer_cycle < duty_cycle){
            LED1 = 1;
        }
        else{
            LED1 = 0;
        }
        key = read_digital_keypad(LEVEL);
        if(key==SW1){
            duty_cycle = 100;
            flag =1;
            sec =0;
        }
        if(sec ==5 && flag== 1){  
            duty_cycle = 10;
            flag = 0;
        }
    }
    return;
}
