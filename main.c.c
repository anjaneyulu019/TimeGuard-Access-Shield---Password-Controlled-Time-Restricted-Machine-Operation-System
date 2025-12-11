#include<lpc21xx.h>
#include<string.h>
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"
#include "kpm.h"
#include "kpm_defines.h"
#include "rtc.h"
#include "rtc_defines.h"
#include "mini.h"
#include "init.h"
#define LED 18
char key;
int main()
{
	//char key;
	IODIR0|=(0XFF<< lcd_data_pins)|(7<<lcd_rs)|(1<<LED);
	interrupt();
  initlcd();
 	Init_kpm();
  init_time();
	cmdlcd(0x80);
	strlcd("WELCOME ...");
	delay_ms(1000);
  while(1)
 {
	cmdlcd(0x01);
	delay_ms(10); 
	rtc_time();
	password();
	
 }	
}


	
