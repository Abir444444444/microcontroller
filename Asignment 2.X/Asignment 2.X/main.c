/*
 * File:   main.c
 * Author: DELL
 *
 * Created on 8 July, 2026, 3:52 PM
 */

#pragma config WDTE = OFF
#include <xc.h>

void init_config(){
    TRISB0 = 1;
    TRISD =0x00;
    PORTD =0x00;
}
void main(void) {
    init_config();
    unsigned char direction = 0;
    unsigned char state = 0;
    unsigned char once = 1;
    unsigned int delay =0;
    while(1){
        if(RB0 == 0&&once){
            direction =!direction;
            state =!state;
            once=0;
        }
        else if(RB0 == 1){
            once=1;
        }
        if(++delay == 50000)
        continue;

        delay = 0;
        if(direction==0){                    
            if(state==0){                     //TOP -> BOTTOM ON 
                PORTD = PORTD <<1|1;
                if(PORTD == 0xFF)
                    state = 1;
            }
            else{
                PORTD = PORTD <<1;            //TOP -> BOTTOM OFF 
                if(PORTD == 0x00)
                    state = 0;
            }
        }
        else{
             if(state==0){
                PORTD = PORTD >>1|0x80;      // BOTTOM -> TOP ON 
                if(PORTD == 0xFF)
                    state = 1;
            }
            else{
                PORTD = PORTD >>1;          // BOTTOM -> TOP OFF
                if(PORTD == 0x00)
                   state = 0;
            }  
        }
       for(unsigned int i = 0; i < 50000; i++);

    }
 }
