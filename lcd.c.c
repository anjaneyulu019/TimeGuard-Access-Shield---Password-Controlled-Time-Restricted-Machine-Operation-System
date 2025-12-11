#include"delay.h"
#include"lcd.h"
#include"lcd_defines.h"
#include<lpc21xx.h>

//WRTRING TO LCD PINS...////

void write2pins(unsigned char ch)
{
	IOCLR0=1<<lcd_rw;
	IOCLR0=0xff<<lcd_data_pins;
	IOSET0=ch<<lcd_data_pins;
	IOSET0=1<<lcd_en;
	delay_ms(1);
	IOCLR0=1<<lcd_en;
	delay_ms(1);
}
	
//// COMMAND  LCD.....///

void cmdlcd(unsigned char cmd)
	
{
	IOCLR0=1<<lcd_rs;
	write2pins(cmd);
	//delay_ms(2);
}
	



///INITIALISATION LCD...////

void initlcd(void)
{
delay_ms(15);
cmdlcd(MODE_8BIT_1LINE);
delay_us(4100);
cmdlcd(MODE_8BIT_1LINE);
delay_ms(1);
cmdlcd(MODE_8BIT_1LINE);
cmdlcd(MODE_8BIT_2LINE);
cmdlcd(DSP_ON_CUR_OFF);
cmdlcd(CLEAR_LCD);
cmdlcd(SHIFT_CUR_RIGHT);
	
}


//CHARCTER VALUES DISPLAY ON LCD..../////

void charlcd(unsigned char ch)
{
	IOSET0=1<<lcd_rs;
	write2pins(ch);
	//delay_ms(1);
}
void strlcd(char *str)
{
	while(*str)
	{
		charlcd(*str++);
		//delay_ms(1);
	}
	
}

//// INTEGER VALUES DIPLAY ON LCD..../////

void int_lcd(int num)
{
	int arr[10];
	int i=0;
	while(num)
	{
		arr[i++]=num%10+48;
		num/=10;
	}
	for(--i;i>=0;i--)
	{
		charlcd(arr[i]);
	}
}


