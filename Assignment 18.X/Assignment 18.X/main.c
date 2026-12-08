/*
 * File:   main.c
 */

#include <xc.h>
#include "clcd.h"
#include <string.h>

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

static void init_config(void) {
    init_clcd();
}

void main(void) {
    init_config();
    char str[17]="count:0000000099";
    unsigned char delay = 0;
    while (1) {
        clcd_print("DOWN COUNTER", LINE1(0));
        clcd_print(str, LINE2(0));
        if(delay++ == 50){
            delay = 0;
           if(strcmp(&str[6], "0000000000") != 0){
            str[15]--;
            for(unsigned char i=15;i>=7;i--){
             if(str[i] < '0'){
                str[i]='9';
                str[i-1]--;
                }
            }
        }
            
    }
    }
}
