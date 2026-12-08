
#include <xc.h>
#include "clcd.h"
#include "ll.h"
#include "timer.h"
#include "mo.h"
#include "matrix_keypad.h"

#pragma config WDTE = OFF

// INITIALIZE AND CONFIGURE ALL REQUIRED PHERIPHERALS
void init_config(){
    init_clcd();
    init_matrix_keypad();
     //CONFIGURE FAN PIN AS OUTPUT AND INITIALLY TURN FAN OFF
    FAN_DDR = 0;
    FAN = 0;
    //CONFIGURE BUZZER PIN AS OUTPUT AND TURN BUZZER OFF
    BUZZER_DDR = 0;
    BUZZER = 0;
    // INITIALIZE TIMER2
    init_timer2();
    // ENABLE PERIPHERAL INTERRUPTS
    PEIE = 1;
    // ENABLE GLOBAL INTERRUPTS
    GIE = 1;
    
}

//DEFAULT SCREEN -> POWER_SCREEN
unsigned char operation_flag = POWER_SCREEN;
unsigned char sec,min;
void main(void) {
    // FLAG USED TO CONTROL CONVECTION MODE OPERATION
    unsigned flag;
    // STORE PRESSED KEYPAD KEY
    unsigned char key;
    unsigned char reset_flag = RESET_NOTHING;
    // INITIALIZE ALL PERIPHERALS
    init_config();
    while(1){
        // POWER ON SCREEN
        if(operation_flag == POWER_SCREEN){
            for(unsigned char i=0;i<16;i++){
                clcd_putch(BAR,LINE1(i));
            }
            clcd_print("POWERING ON ",LINE2(2));
            clcd_print("MICROWAVE OVEN",LINE3(0));
            for(unsigned char i=0;i<16;i++){
                clcd_putch(BAR,LINE4(i));
            }
            __delay_ms(2000);
           // CHANGE POWER SCREEN TO MENU SCREEN
            operation_flag = MENU_SCREEN;
            clear_screen();
        }
        // READ KEY FROM MATRIX KEYPAD
        key = read_matrix_keypad(STATE);
         // MENU SCREEN
        if(operation_flag == MENU_SCREEN){
            // KEY 1 -> MICRO MODE
            if(key == 1){
                clear_screen();
                operation_flag = MICRO_MODE;
                reset_flag = RESET_MODE;
                clcd_print("  POWER = 900W  ",LINE2(0));
                __delay_ms(1000);
                clear_screen();
            }
            // KEY 2 ->  GRILL MODE
            else if(key == 2){
                clear_screen();
                operation_flag = GRILL_MODE;
                reset_flag = RESET_MODE;
            }
            // KEY 3 -> CONVECTION MODE
            else if(key == 3){
                clear_screen();
                operation_flag = CONVECTION_MODE;
                reset_flag = RESET_MODE;
                flag = 0;
            }
            // KEY 4 -> START MODE
            else if(key == 4){
                clear_screen();
                // SET DEFAULT TIME TO 30 SECS
                sec = 30;
                min = 0;
                // TURN FAN ON
                FAN = 1;
                // START TIMER2
                TMR2ON = 1;
                // CHANGE TO DISPLAY TIME SCREEN
                operation_flag = DISPLAY_TIME;
            }
        }
         // DISPLAY TIME SCREEN
        else if(operation_flag == DISPLAY_TIME){
            // KEY 4 ADDS 30 SECS
            if(key == 4){
                sec +=30;
                if(sec>=60){
                    min++;
                    sec = sec -60;
                }
                // LIMIT MAXIMUM TIME TO 59:59
                if(min>59){
                    min = 59;
                    sec = 59;
                }
            }
            // KEY 5 PAUSES THE MICROWAVE
            else if(key == 5){
                operation_flag = PAUSE;
            }
            // KEY 6 STOPS THE MICROWAVE
            else if(key == 6){
                operation_flag = STOP;
            }
        }
        // PAUSE SCREEN
        else if(operation_flag == PAUSE){
            if(key == 4){
                FAN = 1;
                TMR2ON = 1;
                // RETURN TO DISPLAY TIME SCREEN
                operation_flag = DISPLAY_TIME;
            }
            else if(key == 6){
                operation_flag = STOP;
            }
            
        }
        
        switch(operation_flag){
            // DISPLAY MAIN MENU
            case MENU_SCREEN:
                display_menu();
                break;
            // MICRO MODE
            case MICRO_MODE:
                set_time(key,reset_flag);
                break;
            // GRILL MODE
            case GRILL_MODE:
                set_time(key,reset_flag);
                break;
            // CONVECTION MODE
            case CONVECTION_MODE:
               if(flag == 0){
                  // FLAG 0 -> TEMPERATURE SETTING
                 if (set_temp(key,reset_flag)== 1){
                    // RESET TIME SETTING 
                    reset_flag = RESET_MODE;
                    // MOVE TO TIME SETTING
                    flag = 1;
                    continue; 
                 }
               }
               // FLAG 1 -> TIME SETTING
               else if(flag == 1){
                    set_time(key,reset_flag);
               }
                break;
            // DISPLAY CURRENT COOKING TIME
            case DISPLAY_TIME:
                time_screen();
                break;
             // PAUSE STATE
            case PAUSE:
                FAN = 0;
                TMR2ON = 0;
                break;
            // STOP STATE
            case STOP:
                FAN = 0;
                TMR2ON = 0;
                clear_screen();
                // RETURN TO MENU
                operation_flag = MENU_SCREEN;
                break;
        }
         // RESET RESET FLAG AFTER EVERY LOOP
        reset_flag = RESET_NOTHING;
                
    }
}