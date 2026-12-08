/* 
 * File:   cbb.h
 * Author: DELL
 *
 * Created on 20 August, 2026, 5:46 PM
 */

#ifndef CBB_H
#define	CBB_H

#define DASH_BOARD_SCREEN   0x01
#define PASSWORD_SCREEN     0x02
#define MENU_SCREEN         0x03
#define VIEW_LOG            0x04
#define CLEAR_LOG           0x05            
#define DOWNLOAD_LOG        0x06           
#define SET_TIME            0x07          
#define CHANGE_PWD          0x08

              

#define RESET_PASSWORD_FLAG 0xF1
#define RESET_TIMER         0xF2
#define RESET_MENU_SCREEN   0xF3 
#define NEW_PWD             0xF4
#define RESET_NOTHING       0xFF


#define TIME_OUT            0x11
#define RETURN_SUCCESS      0x22
#define WRONG_PASSWORD      0x33

void display_time(void);

void log_event(unsigned char event[], unsigned char speed);

void display_dashboard(unsigned char event[], unsigned char speed);

unsigned char check_password(unsigned char key,unsigned char result_flag);

unsigned char menu_screen(unsigned char key ,unsigned char reset_flag);

void view_log(unsigned char key);

void save_time(void);

void clear_log(void);

void download_log(void);

void char_to_BCD(void);

void set_timer(unsigned char key, unsigned char reset_flag);

unsigned char change_pwd(unsigned char key,unsigned char reset_flag);

#endif	/* CBB_H */

