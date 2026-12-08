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
    char str[17]="count:0000000000";
    unsigned char delay = 0;
    while (1) {
        clcd_print("UP COUNTER", LINE1(0));
        clcd_print(str, LINE2(0));
        if(delay++ == 50){
            delay = 0;
            
            str[15]++;
            for(unsigned char i=15;i>=7;i--){
             if(str[i] > '9'){
                str[i]='0';
                str[i-1]++;
                }
            }
            if(strcmp(&str[6],"9999999999") == 0){
                break;
            }
        }
            
    }
    return;
}
