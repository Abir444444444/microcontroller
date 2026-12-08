#include <xc.h>
#include "timer.h"
#include "ssd.h"
#include "digital_keypad.h"


#pragma config WDTE = OFF

unsigned char ssd[4];
unsigned char digit[] ={ZERO, ONE, TWO, THREE,FOUR, FIVE, SIX, SEVEN,EIGHT, NINE};
unsigned char hr = 12, min = 0,sec = 0,flag = 0,flag1 = 0;
unsigned char mod_flag = 0,field_flag = 0;
unsigned char key;



void init_config(void){
    init_timer0();
    PEIE = 1;
    GIE = 1;
}
void main(void)
{
    init_config();
    init_digital_keypad();
    init_ssd();

    while(1)
    {
        key = read_digital_keypad(STATE);

        if(key == SW1 && mod_flag == 0)
        {
            if(field_flag == 0)
            {
                // Minute selected
                min++;

                if(min == 60)
                {
                    min = 0;
                }
            }
            else
            {
                // Hour selected
                hr++;

                if(hr == 24)
                {
                    hr = 0;
                }
            }
        }

        if(key == SW2 && mod_flag == 0)
        {
            if(field_flag == 0)
            {
                // Minute selected
                if(min == 0)
                {
                    min = 59;
                }
                else
                {
                    min--;
                }
            }
            else
            {
                // Hour selected
                if(hr == 0)
                {
                    hr = 23;
                }
                else
                {
                    hr--;
                }
            }
        }

        if(key == SW3 && mod_flag == 0)
        {
            field_flag = !field_flag;
        }

        if(key == SW4)
        {
            mod_flag = !mod_flag;
        }
        
        if(mod_flag == 1)
        {
            if(sec == 60)
            {
                sec = 0;

                min++;

                if(min == 60)
                {
                    min = 0;

                    hr++;

                    if(hr == 24)
                    {
                        hr = 0;
                    }
                }
            }
        }
        if(mod_flag == 1){
          
            ssd[0] = digit[hr / 10];
            ssd[1] = digit[hr % 10];

            ssd[2] = digit[min / 10];
            ssd[3] = digit[min % 10];

            if(flag)
            {
                ssd[1] = ssd[1] | DP;
            }
        }
        else{
            if(field_flag == 0){
                ssd[0] = 0X00;
                ssd[1] = 0X00;

                if(flag1){
                    ssd[2] = digit[min / 10];
                    ssd[3] = digit[min % 10];
                }
                else{
                    ssd[2] = 0x00;
                    ssd[3] = 0x00;
                }
            }
            else{

               if(flag1){
                    ssd[0] = digit[hr / 10];
                    ssd[1] = digit[hr % 10];
                }
               else{
                    ssd[0] = 0x00;
                    ssd[1] = 0x00;
                }

                ssd[2] = digit[min / 10];
                ssd[3] = digit[min % 10];
            }
        }

        display(ssd);
    }
}

