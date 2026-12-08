#include "clcd.h"
#include "matrix_keypad.h"
#include "timer.h"
#include "mo.h"

// DEFINED VARIABLES USED FOR DIFFERENT MODES 
static unsigned char key_count;
static unsigned char blink_flag;
static unsigned char field_flag;
static unsigned char delay;
static int temp;

extern unsigned char operation_flag;
extern unsigned char sec;
extern unsigned char min;

static int temp;

// DISPLAY MAIN MENU
void display_menu(void){   
    clcd_print("1.MICRO",LINE1(0));
    clcd_print("2.GRILL",LINE2(0));
    clcd_print("3.CONVECTION",LINE3(0));
    clcd_print("4.START",LINE4(0));
   
}

// SET COOKING TIME 
void set_time(unsigned char key, unsigned char reset_flag){  
    // RESET TIME SETTING VARIABLES
    if(reset_flag == RESET_MODE){
        // RESET SECONDS
        sec = 0;
         // RESET MINUTES
        min = 0;
        // RESET BLINK DELAY
        delay = 0;
        // RESET BLINK FLAG
        blink_flag = 0;
        // START WITH SECS FIELD
        field_flag = 0;
        // IGNORE CURRENT KEY DURING RESETTING
        key = ALL_RELEASED;
        // RESET KEY COUNT
        key_count = 0;
        // DISPLAY TIME SETTING SCREEN
        clcd_print("TIME : ",LINE2(0));
        clcd_print("*:CLEAR  #:ENTER",LINE4(0));
    }
    // CONTROL BLINKING OF CURRENT FIELD
    if(delay++ == 10){
        delay = 0;
        blink_flag = !blink_flag;
    }
    if((key != '*') && (key != '#') && (key != ALL_RELEASED)){
      if( key_count<4){
        // FIRST FIELD = SECONDS
        if(field_flag == 0){
            // ADD DIGIT TO SECONDS
            sec = sec * 10 + key;
             // INCREMENT KEY COUNT
            key_count++;
            // AFTER TWO DIGITS MOVE TO MINUTES
            if(key_count == 2){
               field_flag = 1;
            }
        }
        // SECOND FIELD = MINUTES
        else if(field_flag == 1){
            // ADD DIGIT TO MINUTES
             min = min * 10 + key;
             key_count++;
        }
      }
    }
    // CLEAR KEY
    else if(key == '*'){
         // CLEAR SECONDS FIELD
        if(field_flag == 0){
            sec = 0;
            key_count = 0;
        }
         // CLEAR MINUTES FIELD
        else{
            min = 0;
            key_count = 2;
        }
    }
    // ENTER KEY
    else if(key == '#'){
        // LIMIT SECONDS TO 59
        if(sec > 59){
            sec = 59;
        }
         // LIMIT MINUTES TO 59
        if(min > 59){
            min = 59;
        }
         // CLEAR LCD
        clear_screen();
        // CHANGE TO DISPLAY TIME STATE
        operation_flag = DISPLAY_TIME ;
        // TURN FAN ON
        FAN = 1;
        // START TIMER2
        TMR2ON = 1; 
    }
    
    // DISPLAY TIME SETTING SCREEN
    clcd_putch(':', LINE2(9));
     // SECONDS FIELD IS BEING ENTERED
    if(field_flag == 0){
        // BLINK SECONDS FIELD
        if(blink_flag){
          clcd_putch(sec/10 + '0', LINE2(10));
          clcd_putch(sec%10 + '0', LINE2(11));
        }
        else{
          clcd_putch(' ', LINE2(10));
          clcd_putch(' ', LINE2(11));
        }
        // DISPLAY MINUTES
        clcd_putch(min/10 + '0', LINE2(7));
        clcd_putch(min%10 + '0', LINE2(8));
    }
     // MINUTES FIELD IS BEING ENTERED
    else{
        // DISPLAY SECONDS
        clcd_putch(sec/10 + '0', LINE2(10));
        clcd_putch(sec%10 + '0', LINE2(11));
        // BLINK MINUTES FIELD
        if(blink_flag){
          clcd_putch(min/10 + '0', LINE2(7));
          clcd_putch(min%10 + '0', LINE2(8));
        }
        else{
          clcd_putch(' ', LINE2(7));
          clcd_putch(' ', LINE2(8));
        }
    }
}

// DISPLAY RUNNING COOKING TIME
void time_screen(void){
    clcd_print("TIME : ",LINE1(0));
     // DISPLAY MINUTES
    clcd_putch(min/10 + '0', LINE1(8));
    clcd_putch(min%10 + '0', LINE1(9));
    
    clcd_putch(':', LINE1(10));

   // DISPLAY SECONDS
    clcd_putch(sec/10 + '0', LINE1(11));
    clcd_putch(sec%10 + '0', LINE1(12));  
     // DISPLAY CONTROL OPTIONS
    clcd_print("4.START/RESUME",LINE2(0));
    clcd_print("5.PAUSE",LINE3(0));
    clcd_print("6.STOP",LINE4(0));
    
     // CHECK WHETHER COOKING TIME IS OVER
    if(sec == 0 && min == 0){
        clear_screen();
        FAN = 0;
        // DISPLAY TIME UP MEAL MESSAGE
        clcd_print("   TIME UP!!   ",LINE2(0));
        clcd_print("ENJOY YOUR MEAL",LINE3(0));
         // TURN BUZZER ON
        BUZZER = 1;
        // KEEP BUZZER ON FOR 2 SECONDS
        __delay_ms(2000);
        clear_screen();
        // TURN BUZZER OFF
        BUZZER = 0;
        TMR2ON = 0; 
        // RETURN TO MENU SCREEN
        operation_flag = MENU_SCREEN;
    }
}

// SET CONVECTION TEMPERATURE
unsigned char set_temp(unsigned char key, unsigned char reset_flag){
    // RESET TEMPERATURE SETTING
    if(reset_flag == RESET_MODE){
        key_count = 0;
        delay = 0;
        blink_flag = 1;
         // RESET TEMPERATURE
        temp = 0;
        key = ALL_RELEASED; 
         // DISPLAY TEMPERATURE SETTING SCREEN
        clcd_print(" SET TEMP( *C) ",LINE1(0));
        clcd_print(" TEMP = ",LINE2(0));
        clcd_putch(DEGREE,LINE2(11));
        clcd_print("*:CLEAR  #:ENTER",LINE4(0));  
    }
     // CONTROL TEMPERATURE BLINKING   
    if(delay++ == 10){
        delay = 0;
        blink_flag = !blink_flag;
    }
      // NUMBER KEY PRESSED
    if((key != '*') && (key != '#') && (key != ALL_RELEASED)){
          // INCREMENT ENTERED DIGIT COUNT
        key_count++; 
        // ACCEPT MAXIMUM 3 DIGITS
        if(key_count <=3){
            // ADD NEW DIGIT TO TEMPERATURE
             temp = temp * 10 + key;   
        }  
    }
    // CLEAR TEMPERATURE
    else if(key == '*'){
         // RESET TEMPERATURE & DIGIT COUNT
            temp = 0;
            key_count = 0;
    }
    // ENTER TEMPERATURE
    else if (temp <= MAX_TEMP){
      if(key == '#'){
        clear_screen();
         // DISPLAY PRE-HEATING MESSAGE
        clcd_print("  PRE-HEATING ",LINE1(0));
        clcd_print("TIME REM. = ",LINE3(0));
        sec = 30; //pre heating period
        TMR2ON = 1;
        // PRE-HEATING COUNTDOWN
        while(sec != 0){
            clcd_putch((sec/100) + '0',LINE3(12));
            clcd_putch((sec/10)%10 + '0',LINE3(13));
            clcd_putch((sec%10) + '0',LINE3(14)); 
        }
         // PRE-HEATING COMPLETED
        if(sec == 0){
            clear_screen();
            TMR2ON = 0;
            return 1;
        }   
      }
    }  
    // INVALID TEMPERATURE
    else if(temp > MAX_TEMP ){
        // RESET TEMPERATURE & DIGIT COUNT
        temp = 0;
        key_count = 0;
    }
     // DISPLAY TEMPERATURE BY BLINKING 
    if(blink_flag){
        clcd_putch((temp/100) + '0',LINE2(8));
        clcd_putch(((temp/10)%10) + '0',LINE2(9));
        clcd_putch( (temp%10) + '0',LINE2(10));
    
    }
    else{
        clcd_putch(' ',LINE2(8));
        clcd_putch(' ',LINE2(9));
        clcd_putch(' ',LINE2(10));
    } 
    // RETURN THAT PRE-HEATING IS NOT COMPLETED
    return 0;
}
