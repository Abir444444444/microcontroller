/*
 * File:   main.c
 */

#include <xc.h>
#include "main.h"
#include "Digital_keypad.h"
#include "timer0.h"

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

static void init_config(void) {
    LED_ARRAY1 = 0x00;
    LED_ARRAY1_DDR = 0x00;
    init_timer0();
    
    /* Enable all the Global Interrupts */
    GIE = 1;
}
unsigned char timer_cycle = 0;
void main(void) {
    init_config();
    init_digital_keypad();

    unsigned char duty_cycle = 50;
    unsigned char key;
    int wait = 0;
    while (1) {
        key = read_digital_keypad(LEVEL);
        if(wait++ == 500){
            wait = 0;
        if(key == SW1){
            if(duty_cycle < PERIOD)
                duty_cycle++;
        }
        else if(key == SW2){
            if(duty_cycle > 0)
                duty_cycle--;
        }
        }
            
        if(timer_cycle < duty_cycle){
            LED1 = 1;
        }
        else{
            LED1 = 0;
        }
       
     }
    return;
 }
