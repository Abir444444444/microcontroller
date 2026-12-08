#ifndef MO_H
#define	MO_H

#include <xc.h>
#include "timer.h"


#define POWER_SCREEN        0x01
#define MENU_SCREEN         0x02
#define MICRO_MODE          0x03
#define GRILL_MODE          0x04
#define CONVECTION_MODE     0x05            
#define DISPLAY_TIME        0x06           
#define PAUSE               0x07          
#define STOP                0x08
#define BAR                 0xFF
#define FAN_DDR             TRISC2
#define FAN                 RC2
#define BUZZER_DDR          TRISC1
#define BUZZER              RC1
#define MAX_TEMP            180
              

#define RESET_MODE          0xF1
#define RESET_NOTHING       0xF2

void display_menu(void);
void set_time(unsigned char key, unsigned char reset_flag);
void time_screen(void);
unsigned char set_temp(unsigned char key, unsigned char reset_flag);

#endif	/* MO_H */

