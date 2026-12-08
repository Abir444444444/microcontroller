/* 
 * File:   main.c
 * Author: DELL
 *
 * Created on 3 July, 2026, 10:24 AM
 */

#pragma config WDTE = OFF
#include <xc.h>
void init_config(){
    //configure PORTB as output
    TRISB = 0x00;
}

void main(void) {
    init_config();
    unsigned char i =0;
    unsigned long int delay = 50000;
    while(1){
        if(delay-- == 0){
            delay = 50000;
            if(i < 8){
                PORTB = PORTB <<1 |1;
                i++;
            }
            else if(i < 16){
                PORTB = PORTB <<1 ;
                i++;
            }
            else if(i < 24){
                PORTB = PORTB >> 1 | 0x80 ;
                i++;
            }
            else if(i < 36){
                PORTB = PORTB >> 1 ;
                i++;
            }
            else{ 
                i=0;
            }
        }
    }
}
                
             