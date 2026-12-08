/*
 * File:   main.c
 */

#include <xc.h>
#include "uart.h"
#include "clcd.h"
#include <string.h>

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

static void init_config(void) {
    init_uart(9600);
    
    
}

void main(void) {
    unsigned char key;
    
    init_config();
    init_clcd();
    char str1[17]="                ";
    char str2[17]="                ";
    char count = 0;
    char ch ;
    while (1) {
         ch = getchar();
         if(count < 16){
           str1[count] = ch;
           clcd_putch(ch, LINE1(count));
         }
         else if(count < 32){
             str2[count - 16] = ch;
             clcd_putch(ch, LINE2(count - 16));
         }
         if(count >= 31){
             strcpy(str1,str2);
             for(char i = 0; i < 16; i++){
                  str2[i] = ' ';
             }
             clcd_print(str1, LINE1(0));
             clcd_print(str2, LINE2(0));
             count = 16;
         }
         else
          count++;    
    }
    return;
}
