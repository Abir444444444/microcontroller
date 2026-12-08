/*
 * File:   main.c
 */

#include <xc.h>
#include "clcd.h"
#include "matrixkeypad.h"

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

int my_strcmp(const char *str1,const char *str2){
    while(*str1 && (*str1 ==*str2)){
        str1++;
        str2++;
    }
     return *str1 - *str2;
}   

static void init_config(void) {
    init_clcd();
    init_matrix_keypad();
    
}

void main(void) {
    unsigned char key;
    char pass[9] = "00001111";
    char user_pass[9];
    unsigned char i = 0;
    unsigned char attempt = 4;
    unsigned char flag = 0;
    unsigned char cursor_delay = 0; 
    unsigned char cursor_flag = 0; 
    unsigned int wrong_delay = 0; 
    unsigned char wrong_msg = 0;
    init_config();
    
    clcd_print(" ENTER PASSWORD ", LINE1(0));
    while (1) {
        key = read_matrix_keypad(STATE);  // 0 1 2 3 4 5 6 7 8 9 '*' '#'  ALL_RELEASED
        if(i < 8){
            if(cursor_delay++ >= 10 && wrong_msg == 0) { 
                cursor_delay = 0; 
                cursor_flag = !cursor_flag; 
                if(cursor_flag == 0) { 
                clcd_putch('_', LINE2(i)); }
                else{ 
                clcd_putch(' ', LINE2(i)); } 
            }


            if(key == 1){
                user_pass[i]='1';
                clcd_putch('*', LINE2(i));
                i++;
            }
            else if(key == 0){
                user_pass[i]='0';
                clcd_putch('*', LINE2(i));
                i++;
                    
            }
            if(i == 8) { 
                user_pass[8] = '\0';
            }
        }
        else if(i==8 && flag == 0 && wrong_msg == 0){
            if(my_strcmp(pass,user_pass) == 0){
                flag =1;
            }
            else{
                attempt--;
                if(attempt == 0){
                    flag = 2;
                }
                if(flag == 0){
                  clcd_print(" WRONG PASSWORD ", LINE1(0));
                  clcd_print("ATTEMPT LEFT -", LINE2(0));
                  clcd_putch(attempt + '0', LINE2(14));
                  wrong_msg = 1; 
                  wrong_delay = 0;
          
                }
                    
            }
        }
        if(flag == 1){
            clcd_print("CORRECT PASSWORD", LINE1(0));
            clcd_print(   pass, LINE2(0));
        }
        else if(flag == 2){
            clcd_print(" USER BLOCKED  ", LINE1(0));
            clcd_print("RESET THE BOARD", LINE2(0));
        }
        if(wrong_msg == 1) { 
            if(wrong_delay++ >= 5000) { 
                wrong_delay = 0; 
                wrong_msg = 0; 
                clcd_print("               ", LINE1(0)); 
                clcd_print("               ", LINE2(0));
                clcd_print(" ENTER PASSWORD ", LINE1(0)); 
                i = 0;
            }  
        }
        
    }
    return;
}

// Matrix keypad
// No Key Pressed