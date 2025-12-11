#include<lpc21xx.h>
#include"rtc.h"
#include"rtc_defines.h"
#include"lcd_defines.h"
#include"lcd.h"
char week[][4]= {"SUN","MON","TUE","WED","THU","FRI","SAT"};


///INITIALISATION RTC.....///

void init_time(void)
{
	
    CCR = 1<<1;

    PREINT  = PREINT_VAL;
    PREFRAC = PREFRAC_VAL;
    CCR = (1<<0) | (1<<4);
    HOUR  = 12;
    MIN   = 20;
    SEC   = 0;
    DOM   = 01;
    MONTH = 12;
    YEAR  = 2025;
    DOW   = 1;
}



//RTC DIPLAY TIME ..../////

void display_time_date()
{
	  //cmdlcd(0x01);
    cmdlcd(0x80);
	  int_lcd(DOM);
	  charlcd('/');
	  int_lcd(MONTH);
	  charlcd('/');
	  int_lcd(YEAR);
	  strlcd(" ");
	  strlcd(week[DOW]);
    cmdlcd(0xc0);
    charlcd((HOUR/10) + '0');
    charlcd((HOUR%10) + '0');
    charlcd(':');
    charlcd((MIN/10) + '0');
    charlcd((MIN%10) + '0');
    charlcd(':');
    charlcd((SEC/10) + '0');
    charlcd((SEC%10) + '0');
}
