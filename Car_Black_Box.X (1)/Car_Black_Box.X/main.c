
#include <xc.h>
#include "Adc.h"
#include "Clcd.h"
#include "digital_keypad.h"
#include "ds1307.h"
#include "i2c.h"
#include "cbb.h"
#include "timer.h"
#include <string.h>

#pragma config WDTE = OFF

// INITIALIZE AND CONFIGURE ALL REQUIRED PHERIPHERALS
void init_config(){
    init_adc();
    init_clcd();
    init_digital_keypad();
    init_i2c(100000);
    init_ds1307();
    init_timer2();
    PEIE = 1;
    GIE = 1;
    
}


unsigned char *gear[]={"GN","GR","G1","G2","G3","G4"};
void main(void) {
    //DEFAULT SCREEN -> DASH BOARD SCREEN 
    unsigned char screen_flag = DASH_BOARD_SCREEN;
    unsigned char reset_flag = RESET_NOTHING;
    //DEFAULT EVENT -> ON
    unsigned char event[3]="ON";
    unsigned char gr = 0;
    unsigned char speed = 0;
    unsigned char key;
    unsigned char prev_speed;
    unsigned char menu_pos ;
    init_config();
    while(1){
        //read speed
        prev_speed = speed;
        speed = (unsigned char) (read_adc(CHANNEL0) / 10);
        if(speed >99)
            speed = 99;
        //new event gets log when speed changes
        if(prev_speed != speed){
            log_event(event,speed);
        }
        
        //read keypad 
        key = read_digital_keypad(STATE);
        //delay for deboucing effect
        __delay_us(17200); 
        
        
        //KEY -> SW1 - EVENT - COLLISION
        if(key == SW1){
            strcpy(event,"C ");
            log_event(event,speed);
        }
        //KEY -> SW2 - INCREMENT GEAR ,EVENT - INCREMENTED GEAR
        else if(key == SW2){
            if(gr < 5)
             strcpy(event, gear[++gr]);
            log_event(event,speed);
        }
        //KEY -> SW2 - DECREMENT GEAR ,EVENT - DECREMENTED GEAR
        else if(key == SW3){
            if(gr > 0)
             strcpy(event, gear[--gr]);
            log_event(event,speed);
        }
        
        //IF KEY -> SW4 OR SW5 PRESSED IN DASH BOARD SCREEN THEN SCREEN CHANGE TO PASSWORD SCREEN
        if((key == SW4 || key == SW5) && screen_flag == DASH_BOARD_SCREEN ){
            screen_flag = PASSWORD_SCREEN;
            reset_flag = RESET_PASSWORD_FLAG;
            clear_screen();
            clcd_print("ENTER PASSWORD " , LINE1(0));
            clcd_write(CURSOR_POS, INST_MODE);
            clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
            __delay_us(100); 
            TMR2ON = 1;
            key = ALL_RELEASED;
        }
       
       //IF LONG SW5 IS PRESSED IN MENU SCREEN , SCREEN CHANGED TO DASH BORD SCREEN
       if(screen_flag == MENU_SCREEN && key == L_SW5){
            screen_flag = DASH_BOARD_SCREEN;
            clear_screen();
            clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
             __delay_us(100); 
       } 
       
       //IF LONG SW4 IS PRESSED IN MENU SCREEN THEN DISPLAY MENU SCREEN AND RETURN SELECTED MENU (menu_pos)
       /* MENUS IN MENU SCREEN
        * VIEW LOG
        * CLEAR LOG
        * DOWNLOAD LOG
        * SET TIME
        * CHANGE PASSWORD
        */
       if(screen_flag ==  MENU_SCREEN && key == L_SW4 ){
           clear_screen();
            switch(menu_pos){
                    case 0:      
                        screen_flag = VIEW_LOG;
                        break;
                    case 1:    
                        screen_flag = CLEAR_LOG;
                        break;
                    case 2: 
                        screen_flag = DOWNLOAD_LOG;
                        break;
                    case 3:
                        screen_flag = SET_TIME;
                        reset_flag = RESET_TIMER;
                        break;
                    case 4:  
                        screen_flag = CHANGE_PWD;
                        reset_flag = RESET_PASSWORD_FLAG;
                        break;
            }
            key = ALL_RELEASED;   
        }
        
        //IF KEY -> LONG SW4 IS PRESSED IN VIEW LOG, RETURNS TO MENU SCREEN  
        if(screen_flag == VIEW_LOG && key == L_SW4){
            clear_screen();
            screen_flag = MENU_SCREEN;
            reset_flag = RESET_MENU_SCREEN;
        }
            
        //display screen based screen flag
        switch(screen_flag){
            case DASH_BOARD_SCREEN:
                display_dashboard(event,speed);
                break;
            case PASSWORD_SCREEN:
                switch(check_password(key , reset_flag)){
                   //PASSWORD SCREEN CHANGED TO DASH BOARD SCREEN WHEN TIME OUT OCCURS 
                   case TIME_OUT:
                       screen_flag = DASH_BOARD_SCREEN;
                       clear_screen();
                       clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
                       __delay_us(100); 
                       TMR2ON = 0;
                       break;
                    // CHANGE TO MENU SCREEN WHEN PASSWORD ENTERED CORRECTLY
                    case RETURN_SUCCESS:
                        screen_flag = MENU_SCREEN;
                        reset_flag = RESET_MENU_SCREEN;
                        clear_screen(); 
                        TMR2ON = 0;
                        break;
                   break;
                }
                break;  
            case MENU_SCREEN:
                menu_pos = menu_screen(key , reset_flag);
                break;
            case VIEW_LOG:
                view_log(key);
                break;
            case CLEAR_LOG:
                clear_log();
                screen_flag = MENU_SCREEN;
                reset_flag = RESET_MENU_SCREEN;
                clear_screen();
                break;
            case DOWNLOAD_LOG:
                download_log();
                //WHEN DOWNLOAD LOG SELECTED DL EVENT GET LOGGED AND SEND ALL LOGS TO SERIAL DEVICE
                strcpy(event, "DL");
                log_event(event,speed);
                screen_flag = MENU_SCREEN;
                reset_flag = RESET_MENU_SCREEN;
                clear_screen();
                break;
            case SET_TIME:
                //WHEN KEY -> LONG SW4 IS PRESSED TO SET TIME IN RTC ,IT HAS TO BE CONVERTED TO BCD 
                //AFTER CHANGING TIME SUCCESSFULLY CHANGE THE SCREEN TO DASH BORD SCREEN
                if(key == L_SW4){
                  char_to_BCD();
                  clear_screen();
                  clcd_print("TIME CHANGED", LINE1(0));
                  clcd_print("SUCCESSFULLY  ", LINE2(0));
                  __delay_ms(1500);
                  screen_flag = DASH_BOARD_SCREEN;
                  clear_screen();
                }
                else{
                    // ST EVENT GET LOGGED WHEN SET TIME
                  set_timer(key, reset_flag);
                  strcpy(event,"ST");
                  log_event(event,speed);
                }
                break;  
            case CHANGE_PWD:
                switch(change_pwd(key , reset_flag)){
                     // CP EVENT GET LOGGED WHEN PASSWORD CHANGED SUCCESSFULLY
                    //AND CHANGE THE SCREEN TO MENU SCREEN
                    case RETURN_SUCCESS:
                        strcpy(event,"CP");
                        log_event(event,speed);
                        screen_flag = MENU_SCREEN;
                        reset_flag = RESET_MENU_SCREEN;
                        clear_screen();
                        break;
                    //WHEN PASSWORD DOESNOT MATCH WITH ENTERED PASSWORD RETURN WRONG PASSWORD 
                    //AND CHANGED THE SCREEN TO MENU SCREEN 
                    case WRONG_PASSWORD:
                       screen_flag = MENU_SCREEN;
                        reset_flag = RESET_MENU_SCREEN;
                       clear_screen();
                       break;
                    
                    break;
                }
                break;         
    }
        reset_flag = RESET_NOTHING;
    }
}
 
