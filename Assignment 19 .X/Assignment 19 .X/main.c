/*
 * File:   main.c
 */

#include <xc.h>
#include "clcd1.h"
#include "digital_keypad.h"
#include <string.h>

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

static void init_config(void) {
    init_clcd();
}

void main(void){
    init_config();
    init_digital_keypad();
    char str[17] = "count:0000000000";

    unsigned char key;
    unsigned char i = 15;
    unsigned char mod_flag = 0;
    unsigned char delay = 0;
    unsigned char flag1 = 1;

    while(1){
        key = read_digital_keypad(STATE);
        if(key == SW1 && mod_flag == 0){
            str[i]++;
            if(str[i] > '9'){
                str[i] = '0';
            }
        }

        if(key == SW2 && mod_flag == 0){
            if(i == 6){
                i = 15;
            }
            else{
                i--;
            }
        }

        if(key == SW3)
        {
            mod_flag = !mod_flag;
        }
       if(strcmp(&str[6], "0000000000") != 0){
        if(mod_flag == 0){
            if(delay++ == 10){
                delay = 0;
                flag1 = !flag1;
            }
        }
        if(mod_flag == 1){
            if(delay++ == 10){
                delay = 0;
                /*
                 * Decrement 10-digit number
                 */
                str[15]--;

                for(unsigned char j = 15; j >= 6; j--){
                    if(str[j] < '0'){
                        str[j] = '9';
                        str[j - 1]--;
                    }
                }
            }
        }
        clcd_print("DOWN COUNTER", LINE1(0));

        if(mod_flag == 0 && flag1 == 0)
        {
            char temp = str[i];

            str[i] = ' ';
            clcd_print(str, LINE2(0));

            str[i] = temp;
        }
        else
        {
            clcd_print(str, LINE2(0));
        }
        }
    }
    return;
}
