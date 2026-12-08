/*
 * File:   main.c
 */

#include <xc.h>
#include "clcd.h"
#include "Matrix_keypad.h"
#include "main.h"
#include "timer0.h"

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

static void init_config(void) {
    LED_ARRAY1 = 0x00;
     LED_ARRAY1_DDR = 0x00;
    init_clcd();
    init_matrix_keypad();
    init_timer0();
    GIE = 1;
}

unsigned char timer_cycle = 0;
unsigned char duty_cycle = 0;
#define PROGRESS_BAR 0xFF
void main(void) {
    unsigned char key;
    char arr[11];
   
    init_config();

    while (1) {
        
       key = read_matrix_keypad(LEVEL); 
       
       clcd_print("LED BRIGHTNESS", LINE1(0));
        if(key == 1){
            if(duty_cycle < PERIOD){
                duty_cycle++;
            }
        }
        else if(key == 2){
            if(duty_cycle > 0)
                duty_cycle--;
        }
        for(char i = 0; i < 10; i++){
            arr[i] = ' ';
        }

       for(char i = 0; i < (duty_cycle / 10); i++){
            arr[i] = PROGRESS_BAR;
       }

        arr[10] = '\0';
      
        clcd_print(arr, LINE2(0));
        
    }
    return;
}
