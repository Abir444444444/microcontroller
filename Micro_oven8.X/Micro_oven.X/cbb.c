#include <xc.h>
#include "Adc.h"
#include "Clcd.h"
#include "digital_keypad.h"
#include "ds1307.h"
#include "i2c.h"
#include "cbb.h"
#include "external_eeprom.h"
#include "uart.h"
#include "timer.h"
#include <string.h>

/*GLOBAL VARIABLES */
unsigned char clock_reg[3];
unsigned char return_time;
unsigned char t_sec;

unsigned char time[7];
unsigned char log[11];
static unsigned char mask;
static unsigned char log_flag = 0;
static unsigned char flag = 0;
unsigned char *menu[] = {"View log", "Clear log", "Download log", "Set time", "Change pwd"};

/* Password */
static unsigned char saved_password[4] =  {'1', '1', '1', '1'};

/* Timer */
static unsigned char hour ;
static unsigned char min ;
static unsigned char sec;
static unsigned char field_flag;
unsigned char timer_flag;

/* Log position */
static unsigned char pos = 0;

/* GET RTC TIME */
static void get_time(){
    clock_reg[0] = read_ds1307(HOUR_ADDR); // HH -> BCD 
    clock_reg[1] = read_ds1307(MIN_ADDR); // MM -> BCD 
    clock_reg[2] = read_ds1307(SEC_ADDR); // SS -> BCD 
    
    /* To store the time in HH:MM:SS format */
     // "HH:MM:SS"
    // HH -> 
    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
    time[1] = (clock_reg[0] & 0x0F) + '0';
    
    // MM 
    time[2] = ((clock_reg[1] >> 4) & 0x07) + '0';
    time[3] = (clock_reg[1] & 0x0F) + '0';
    
    // SS
    time[4] = ((clock_reg[2] >> 4) & 0x07) + '0';
    time[5] = (clock_reg[2] & 0x0F) + '0';
    
    time[6] = '\0';  
}

/* DISPLAY RTC TIME */
void display_time(void){
    get_time();
    clcd_putch(time[0], LINE2(0));
    clcd_putch(time[1], LINE2(1));
    clcd_putch(':', LINE2(2));
    clcd_putch(time[2], LINE2(3));
    clcd_putch(time[3], LINE2(4));
    clcd_putch(':', LINE2(5));
    clcd_putch(time[4], LINE2(6));
    clcd_putch(time[5], LINE2(7));
    
}
/* LOG EVENT */
void log_event(unsigned char event[], unsigned char speed){
    unsigned char add;
    // MASK -> 1 WHEN LOGS GET CLEARED
    if(mask == 1){
        mask = 0;
    }
    // LOG FORMAT - RTC EVENT SPEED
    //FIRST STORE RTC TIME IN LOG
    get_time();
    strncpy(log, time , 6);
    //NEXT STORE CURRENT EVENT IN LOG
    strncpy(&log[6],event , 2);
    //THEN STORE CURRENT SPEED IN LOG
    log[8] = speed /10 + '0';
    log[9] = speed %10 + '0';
    log[10] = '\0';
    //1 LOGS CONTAINS 10 BYTES SO TO STORE NEXT LOG AFTER 10 BYTES
    add = pos * 10; // pos = 0 ->0x00 , 0x10 , ....
    
    //store the string into eeprom //0x00 , 0x10 , ....
    external_eeprom_str_write(add, log);
    pos++;
    if(pos == 10){
        //TO INDICATE ALL 10 LOGS HAVE BEEN STORED IN EEPROM 
        log_flag = 1;
        //RESET POS TO 0 FOR STORING NEW LOGS 
        pos = 0;
    }  
    
}

/*DISPLAY DASHBOARD CONTAINS-
 * RTC TIME EVENT SPEED
 * 
 */
void display_dashboard(unsigned char event[], unsigned char speed){
    clcd_print("TIME     EV   SP",LINE1(0));
    display_time();
    clcd_print(event, LINE2(10));
    clcd_putch((speed/10) + '0', LINE2(14));
    clcd_putch((speed%10) + '0', LINE2(15));
}

/* PASSWORD CHECK */
unsigned char check_password(unsigned char key,unsigned char result_flag){
    static unsigned char user_password[4];
    static unsigned char i, attempt;
    //INITIALIZE VARIABLES 
    if(result_flag == RESET_PASSWORD_FLAG){
        attempt = 3;
        i = 0;
        
        user_password[0] = '\0';
        user_password[1] =  '\0' ;
        user_password[2] = '\0' ;
        user_password[3] = '\0' ;
        user_password[4] = '\0';
        
        return_time = 0;
        //PREVENT FROM READING THE KEY AS PASSWORD INPUT WHEN ENTERED IN PASSWORD SCREEN
        key = ALL_RELEASED;   
    }
    //IF ANY KEY NOT PRESSED IN 5 SECONDS THEN RETURNS TIME OUT AND CHANGED SCREEN BACK TO DASH BOARD SCREEN
    if(return_time ==  5){
        return TIME_OUT;
    }
    /*4 FIELD PASSWORD 
     * KEY -> SW4 INTERPRET AS 1 AND DISPLAY * IN CLCD
     * KEY -> SW5 INTERPRET AS 1 AND DISPLAY * IN CLCD
     */
    if(key == SW4 && i < 4 ){
        user_password[i] = '1';
        clcd_putch('*', LINE2(4+i));
        i++;
        return_time = 0;
    }
    else if(key == SW5 && i < 4){
        user_password[i] = '0';
        clcd_putch('*', LINE2(4+i));
        i++;
        return_time = 0;
    }
    /*WHEN 4 KEYS ENTERED AS INPUT FOR PASSWORD THEN COMPARED WITH THE SAVED PASSWORD
     * IF MATCHES WITH SAVE PASSWORD -> LOGIN SUCCESS
     * IF NOT MATCHES -> WRONG PASSWORD, ATTEMPT DECREMENT , AGAIN ENTER PASSWORD
     * IF NO ATTEMPT LEFT -> YOU ARE BOLCKED , WAIT FOR 60 SEC 
    */
    if(i == 4){
        if(strncmp(user_password,saved_password,4) == 0){
            clear_screen();
            clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
           __delay_us(100);
            clcd_print("LOGIN SUCCESS " , LINE1(0));
            __delay_ms(1000);  
            TMR2ON = 0;
            return RETURN_SUCCESS;
        }
        else{
          attempt--;
          if(attempt == 0){
            clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
            __delay_us(100);
            clcd_print("YOU ARE BOLCKED" , LINE1(0));
            clcd_print("WAIT FOR " , LINE2(0));
            
            /* sec should be decremented by your timer ISR. */
            t_sec = 60;
            
            while(t_sec > 0){
                clcd_putch(t_sec/10 + '0' , LINE2(9));
                clcd_putch(t_sec%10 + '0' , LINE2(10));
                
                clcd_print("sec" , LINE2(12));
            }
            //AFTER 60 SEC , AGAIN ATTEMPT SET TO 3
            attempt = 3;
           } 
          //WRONG PASSWORD AND ATTEMPT REDUCES
          else{
            clear_screen();
            clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
            clcd_print("WRONG PASSWORD " , LINE1(0));            
            clcd_print("ATTEMPT LEFT " , LINE2(0));

            clcd_putch(attempt + '0', LINE2(14));
             __delay_ms(1000); 
          }
            clear_screen();
            clcd_print("ENTER PASSWORD " , LINE1(0));  
            clcd_write(CURSOR_POS, INST_MODE);
            clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
            __delay_us(100);
            i = 0;
            return_time = 0;
        }   
    }
    return 0;
}

/* MENU SCREEN */
unsigned char menu_screen(unsigned char key ,unsigned char reset_flag){
    /*menu_pos -> KEY - SW4 SCROLL UP THE MENUS
                ->KEY - SW5 - SCROLL DOWM THE MENUS
    */
    static unsigned char menu_pos;
    if(reset_flag == RESET_MENU_SCREEN){
        menu_pos = 0;
    }
    if(key == SW4 && menu_pos > 0){
        clear_screen();
        menu_pos--;
    }
    else if(key == SW5 && menu_pos < 4){
        clear_screen();
        menu_pos++;   
    }
    // * -> SELECTED MENU 
    if (menu_pos == 0){
        clcd_putch('*', LINE1(0));
        clcd_print(menu[0], LINE1(1));
        clcd_print(menu[1], LINE2(1));
    }
    else if (menu_pos == 4){
        clcd_print(menu[3], LINE1(1));
        clcd_putch('*', LINE2(0));
        clcd_print(menu[4], LINE2(1));
    }
    else{
        clcd_print(menu[menu_pos - 1], LINE1(1));
        clcd_putch('*', LINE2(0));
        clcd_print(menu[menu_pos], LINE2(1));
    }
    //RETURNS SELECTED MENU
    return menu_pos;
}

/* VIEW LOGS */
void view_log(unsigned char key){
    static unsigned char j = 0;
    unsigned char str[11];
    unsigned char index;
    //NO LOGS AVAILABLE WHEN NO LOGS HAVE BEEN ENTERED AND WHEN CLEARED LOG OCCURS
     if((pos == 0 && log_flag == 0)&& mask == 1){
            clcd_print("NO LOGS",LINE1(0));
            clcd_print("AVAILABLE",LINE2(0));
            return;
        }
    /* SW4 -> SCROLLING UP THE LOGS 
     * SW5 -> SCROLLING DOWN THE LOGS 
     */
    if(key == SW4){
        if(j > 0){
            j--; 
            clear_screen();
        }      
    }
    else if(key == SW5){
        if (log_flag == 0){
          if (j < pos - 1){
                j++;
                clear_screen();
          }
        }
        else{
           if(j < 9){
              j++;
              clear_screen();
           }
        }  
    }
    //index -> MAINTAIING THE RECET LOGS AT LAST POSITIONS  AND OLDEST LOGS AT FIRST POSITIONS
    if(log_flag == 0){
        index = j;
    }
    if(log_flag == 1){
        index = pos + j;
        if(index >= 10)
            index = index - 10;
    }
    //READING THE LOGS STORED IN EEPROM AND STORING THE LOG DATA IN FORM OF STRING
    for(unsigned char i = 0; i <10; i++){
            str[i] = read_external_eeprom(i +(index * 10));
    }
    str[10] = '\0';
    //DISPLAY INDEX LOG DATA
    clcd_print("# TIME     EV SP", LINE1(0));
    clcd_putch(j + '0' ,LINE2(0));
    clcd_putch(str[0] ,LINE2(2));
    clcd_putch(str[1] ,LINE2(3));
    clcd_putch(':',LINE2(4));
    
    clcd_putch(str[2] ,LINE2(5));
    clcd_putch(str[3] ,LINE2(6));
    clcd_putch(':',LINE2(7));
    
    clcd_putch(str[4] ,LINE2(8));
    clcd_putch(str[5] ,LINE2(9));
    
    clcd_putch(str[6] ,LINE2(11));
    clcd_putch(str[7] ,LINE2(12));
    
    clcd_putch(str[8] ,LINE2(14));
    clcd_putch(str[9] ,LINE2(15));
}

/* CLEAR LOG*/
void clear_log(void){
    //SET MASK FOR CLEARED LOG
    mask = 1;
    //MAKE POS TO 0 FOR STORING LOG DATA FROM FIRST POSITION 
    pos = 0;
    // MAKE log_flag AS 0 -> LOG IS EMPTY
    log_flag = 0;
    clcd_print("LOGS CLEARED " , LINE1(0));            
    clcd_print(" SUCCESSFULLY " , LINE2(0));
    __delay_ms(1000); 
    
}    

/* DOWNLOAD LOG*/
void download_log(void){
    unsigned char buffer[11];
    unsigned char index;
    // INITIALIZE UART WITH BAUD RATE = 9600
    init_uart(9600);
    puts("DOWNLOAD_LOG ENTERED");
    puts("\r\n");
    //IF CLEARED LOG OCUURED THEN SEND CLEARD LOGS MESSAGE TO SERIAL TEMINAL USING UART COMMMUNICATION
    if(mask == 1){
        puts("Cleared logs");
        puts("\r\n");
        return;
    }
    //IF LOG IS EMPTY THEN SEND NO LOGS AVAILABLE MESSAGE TO SERIAL TEMINAL
    if (pos == 0 && log_flag == 0 ){  
         puts("No logs Available");
         puts("\r\n");
        return;
    }
    //SEND FIRST 10 LOGS DATA AS SAME POSTIONS
    if (log_flag == 0){
       for(unsigned char i = 0; i < pos; i++){
           for(unsigned char j = 0 ; j < 10; j++){
              buffer[j] = read_external_eeprom(j + (i * 10));
           }
           buffer[10] = '\0';
           puts(buffer);
           puts("\r\n");
        }
    }
    /* FIRST READ FROM EEPROM AND STORE IN FORM OF STRING THEN SEND BY MAINTAING THE POSTIONS -> RECET LOGS DATA TO LAST POSTIONS 
     *                                -> OLD LOGS DATA TO FIRST POSTIONS
     */
    else{
        for(unsigned char i = 0; i < 10; i++){
            index = pos + i;
            if(index >= 10)
                index = index - 10;
           for(unsigned char j = 0 ; j < 10; j++){
              buffer[j] = read_external_eeprom(j + (index * 10));
           }
           buffer[10] = '\0';
           puts(buffer);
           puts("\r\n");
        }
    }
}

/* SET TIME*/
void set_timer(unsigned char key, unsigned char reset_flag){
   static unsigned char delay = 0;
   //INITIALIZE VARIABLES TO SET THE TIME
  if(reset_flag == RESET_TIMER){
       hour = 0;
       min = 0;
       sec = 0;
       field_flag = 0;
       timer_flag = 1;
       clear_screen();
       clcd_print("SET TIME", LINE1(0));
  }
  
  if(delay ++ == 10){
      delay = 0;
      timer_flag = !timer_flag;
 }
  //KEY -> SW4 INCREMENT SELECTED FIED
    if(key == SW4){
      //SECONDS FIELD
      if(field_flag == 0){
        sec++;
        if(sec == 60){
            sec = 0;
        }
     }
     //MINUTES FIELD
     else if(field_flag == 1){
         min++;
        if(min == 60){
          min = 0;
        }   
     }
      //HOURS FIELD
     else if(field_flag == 2){
          hour++;
        if(hour == 24){
          hour = 0;
        }
    }
    }
   //KEY -> CHANGE THE SELECTED FIELD 
    if(key == SW5){
        field_flag++;

       if(field_flag > 2)
         field_flag = 0;
    }
    // BLINK THE SELECTED FIELD
   /* HOURS */
    if(field_flag == 2 && timer_flag == 0)
    {
        clcd_putch(' ', LINE2(0));
        clcd_putch(' ', LINE2(1));
    }
    else
    {
        clcd_putch((hour / 10) + '0', LINE2(0));
        clcd_putch((hour % 10) + '0', LINE2(1));
    }

    clcd_putch(':', LINE2(2));

    /* MINUTES */
    if(field_flag == 1 && timer_flag == 0)
    {
        clcd_putch(' ', LINE2(3));
        clcd_putch(' ', LINE2(4));
    }
    else
    {
        clcd_putch((min / 10) + '0', LINE2(3));
        clcd_putch((min % 10) + '0', LINE2(4));
    }

    clcd_putch(':', LINE2(5));

    /* SECONDS */
    if(field_flag == 0 && timer_flag == 0)
    {
        clcd_putch(' ', LINE2(6));
        clcd_putch(' ', LINE2(7));
    }
    else
    {
        clcd_putch((sec / 10) + '0', LINE2(6));
        clcd_putch((sec % 10) + '0', LINE2(7));
    }
}

/* CONVERT SEC, MIN, HOUR SET BY USER TO BCD TO SET RTC TIME*/
void char_to_BCD(void){
        unsigned char BCD;
        BCD = ((sec / 10) << 4) |(sec % 10);
        write_ds1307(SEC_ADDR,BCD);
        
        BCD = ((min / 10) << 4) |(min % 10);
        write_ds1307(MIN_ADDR,BCD);
        
        BCD = ((hour / 10) << 4) |(hour % 10);
        write_ds1307(HOUR_ADDR,BCD); 
}

/* CHANGE PASSWORD*/
unsigned char change_pwd(unsigned char key, unsigned char reset_flag){
    static unsigned char new_password[4];
    static unsigned char confirm_password[4];

    static unsigned char j;
    static unsigned char k;
    static unsigned char pwd_state;

    if(reset_flag == RESET_PASSWORD_FLAG){
        j = 0;
        k = 0;
        pwd_state = 1;

        new_password[0] = '\0';
        new_password[1] = '\0';
        new_password[2] = '\0';
        new_password[3] = '\0';

        confirm_password[0] = '\0';
        confirm_password[1] = '\0';
        confirm_password[2] = '\0';
        confirm_password[3] = '\0';

        return 0;
    }

    /*ENTER NEW PASSWORD SCREEN */
    if(j < 4 && pwd_state)
    {
        pwd_state = 0;

        clear_screen();

        clcd_print("ENTER NEW PWD", LINE1(0));

        clcd_write(LINE2(0), INST_MODE);
        clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
    }

    /* ENTER NEW PASSWORD */
    /* pwd_state -> 0 - ENTERRING NEW PASSWORD
     * pwd_state -> 1 - RE-ENTER PASSWORD TO CONFIRM THE NEW PASSWORD
     */
    
    if(pwd_state == 0){
        if(key == SW4){
            if(j < 4){
                new_password[j] = '1';
                clcd_putch('*', LINE2(j));
                j++;
            }
        }
        else if(key == SW5){
            if(j < 4){
                new_password[j] = '0';
                clcd_putch('*', LINE2(j));
                j++;
            }
        }

        /*
         * New password completed.
         */
        if(j == 4){
            pwd_state = 1;
            k = 0;

            clear_screen();

            clcd_print("RE-ENTER NEW PWD", LINE1(0));

            clcd_write(LINE2(0), INST_MODE);
            clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
            return 0;
        }
    }

    /*CONFIRM NEW PASSWORD */
    else{
        if(key == SW4){
            if(k < 4){
                confirm_password[k] = '1';
                clcd_putch('*', LINE2(k));
                k++;
            }
        }
        else if(key == SW5){
            if(k < 4){
                confirm_password[k] = '0';
                clcd_putch('*', LINE2(k));
                k++;
            }
        }

        /* Four confirmation digits entered */
        if(k == 4)
        {
            if(strncmp(new_password, confirm_password, 4) == 0){
                strncpy(saved_password, confirm_password, 4);
                clear_screen();
                clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
                __delay_us(100);

                clcd_print("PASSWORD CHANGED", LINE1(0));
                clcd_print("SUCCESSFULLY", LINE2(0));
                __delay_ms(1000);

                return RETURN_SUCCESS;
            }
            else{
                clear_screen();
                clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);

                __delay_us(100);

                clcd_print("PASSWORD", LINE1(0));
                clcd_print("MISMATCH", LINE2(0));
                __delay_ms(1000);

                return WRONG_PASSWORD;
            }
        }
    }

    return 0;
}
   