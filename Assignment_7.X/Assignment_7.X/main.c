/*
 * File:   main.c
 */


#include <xc.h>
#include "main1.h"
#include "adc.h"
#pragma config WDTE = OFF      // Watchdog Timer ~Enable bit (WDT ~enabled)

#define PERIOD  100            //set max limit

void glow_led(unsigned short adc_reg_val)
{
    static unsigned char duty_cycle = 0;
    static unsigned int wait = 0;
    static unsigned char program_cycle = 0;

    if (!wait--)
    {
        wait = 50;

        // Convert ADC value (0-1023) to PWM duty cycle (0-100)
        duty_cycle = adc_reg_val  / 10.23;
    }

    if (program_cycle < duty_cycle)
    {
        LED1 = ON;
    }
    else
    {
        LED1 = OFF;
    }

    program_cycle++;

    if (program_cycle >= PERIOD)
    {
        program_cycle = 0;
    }
}

static void init_config(void) {
	LED_ARRAY1 = OFF;
	LED_ARRAY1_DDR = 0x00;         //configuration

	init_adc();
}

void main(void) {
	unsigned short adc_reg_val;
	init_config();

	while (1) 
	{
		adc_reg_val = read_adc();    //read the adc_reg value 
		glow_led(adc_reg_val);
	}
	return;
}