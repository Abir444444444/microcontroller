#include <xc.h>
#include "clcd.h"

#pragma config WDTE = OFF

static void init_config(void)
{
    init_clcd();
}

void main(void)
{
    init_config();

    char str[17] = "GOOD MORNING____";
    char temp;
    unsigned char delay = 0;

    clcd_print("Right Scrolling", LINE1(0));

    while(1)
    {
        clcd_print(str, LINE2(0));

        if(delay++ == 50)
        {
            temp = str[15];

            for(char i = 15; i > 0; i--)
            {
                str[i] = str[i - 1];
            }

            str[0] = temp;

            delay = 0;
        }
    }
}