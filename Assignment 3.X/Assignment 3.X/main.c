/*
 * File:   main.c
 * Author: DELL
 *
 * Created on 10 July, 2026, 4:39 PM
 */


#include <xc.h>
#include "digital_keypad.h"

#pragma config WDTE = OFF
unsigned char i = 0;
void init_config(){
    TRISD = 0x00;   
    PORTD = 0x00;
}
void main(void) {
    init_config();
    init_digital_keypad();
   unsigned char key,flag =1;
   unsigned int delay =0;
    while(1){
        key =read_digital_keypad(STATE);
        
        if(key == SW1){
	       PORTD=0X00;
            i=0;
            flag = 1;
        }
        else if(key == SW2){
           PORTD=0X00;
            i=0;
            flag = 2;
        }
	    else if(key == SW3){
            PORTD=0XAA;
            flag = 3;
        }
	    else if(key == SW4){
           PORTD=0X0F;
            flag = 4;
        }
        else{
         if(++delay >= 50000){
           delay =0;
            if(flag ==1)
              pattern1();
            else if(flag ==2)
		     pattern2();
	        else if(flag ==3)
		     pattern3();
            else if(flag ==4)
		     pattern4();
         }
       }
    }
}
        
