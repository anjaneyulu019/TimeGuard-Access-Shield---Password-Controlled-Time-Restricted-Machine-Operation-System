#include<lpc21xx.h>
#include<string.h>
#include "lcd.h"
#include "lcd_defines.h"
#include "kpm.h"
#include "kpm_defines.h"
#include "mini.h"
#include "delay.h"
#include "rtc.h"
#include "rtc_defines.h"
#include "init.h"

char dob[11]="01-03-2003";
int eint_flag=0;
extern char key;
char pwd[5]="1234";
int login=10,logout=20;




////FORGOT PASSWORD...../////

void forgot(void)
{
        int i;
        char mydob[10];
        while(1)
        {
        cmdlcd(0x01);
        cmdlcd(0x80);
        strlcd("ENTER YOUR DOB");
        cmdlcd(0xc0);
          i=0;
        while(1)
        {
        key=keyscan();
        if(key=='B')
        {
        if(i>0)
					 {
        --i;
        cmdlcd(0x10);
        charlcd(' ');
        cmdlcd(0x10);
        }
        }
        else if(key=='=')
        {
					if(i>0)
        break;
        }
        else
        {
        if(i<10)
        {
					if(((key>=48)&&(key<=57))||(key=='-'))
					{
        mydob[i]=key;
        i++;
        charlcd(key);
					}
        }
        }
        }
        mydob[i]='\0';
        if(strcmp(dob,mydob)==0)
        {
                break;
        }
        else
        {
                cmdlcd(0x01);
                cmdlcd(0x80);
                strlcd("INCORRECT");
                cmdlcd(0xc0);
                strlcd("RE-ENTER");
                delay_s(1);
        }
        }
}




////REAL TIME CLOCK..../////
void rtc_time(void)
{
while(colscan())
{
        display_time_date();


}
        while(colscan()==0);
}




///ENTER FUNCTION....////

int ok(void)
{

        key=keyscan();
        if(key=='=')
        {
                return 0;
        }
        return 1;
}







///PASSWORD FUNCTION....////

int password(void)
{

        int i;
	char mypwd[5];
AGAIN:
cmdlcd(0x01);
cmdlcd(0x80);
strlcd("ENTER PASSWORD");
cmdlcd(0xc0);
i=0;
while(1)
{
key=keyscan();
if(key=='B')
{  
if(i>0)
{
--i;
cmdlcd(0x10);
charlcd(' ');
cmdlcd(0x10);
}
}
else if(key=='=')
{
	if(i>0)
break;
}
else
{
if(i<4)
{
	if((key>=48)&&(key<=57))
	{
mypwd[i]=key;
i++;
charlcd('*');
	}
}
}
}

mypwd[i]='\0';
if(strcmp(pwd,mypwd)==0)
{
        if((HOUR>=login)&&(HOUR<=logout))
					 {
                cmdlcd(0x01);
                cmdlcd(0x80);
                strlcd("SUCCESS");
                delay_ms(800);
        }
        else
        {
                cmdlcd(0x01);
                cmdlcd(0x80);
                cmdlcd(0x01);
                strlcd("PLEASE LOGIN AFTER");
                cmdlcd(0xc0);
                int_lcd(login);
                strlcd(" ");
                strlcd("TIME ONLY");
                delay_ms(800);
                return 0;


        }
}
else
{
        cmdlcd(0x01);
        cmdlcd(0x80);
        strlcd("INCORRECT");
        cmdlcd(0xc0);
        strlcd("1:REENT 2:FORGOT");
        key=keyscan();
        charlcd(key);
        if(key=='1')
        {
                goto AGAIN;
        }
        else if(key=='2')
        {
                forgot();
                newpwd();
					
        }
}
return 1;
}




///NEW PASSWORD FUNCTION....//////


void newpwd(void)
{
        int i=0;

        char cpwd[5];
        cmdlcd(0x01);
                cmdlcd(0x80);
                strlcd("ENTER NEW PWD");
                cmdlcd(0xc0);
                while(1)
                {
                key=keyscan();
                if(key=='B')
                {
                if(i>0)
                {
                --i;
                cmdlcd(0x10);
                charlcd(' ');
                cmdlcd(0x10);
                }
                }
                else if(key=='=')
                {
									if(i>0)
                break;
                }
                else
                {
									 
                if(i<4)
                {
									if((key>=48)&&(key<=57))
									{
                   pwd[i]=key;
                   i++;
                   charlcd(key);
									}
                 }
							 }
						 }
        


                pwd[i]='\0';

                //confirm password
                CONFIRM:
                cmdlcd(0x01);
                cmdlcd(0x80);
                strlcd("CONFIRM NEW PWD");
                cmdlcd(0xc0);
							  i=0;
                while(1)
                {
                key=keyscan();
                if(key=='B')
                {
                if(i>0)
                {
                --i;
                cmdlcd(0x10);
                charlcd(' ');
                cmdlcd(0x10);
                }
                }
                else if(key=='=')
                {
									if(i>0)
                break;
                }
                else
                {
                if(i<4)
                 {
									 if((key>=48)&&(key<=57))
									 {
                   cpwd[i]=key;
                   i++;
                   charlcd('*');
									 }
                 }
                 }
        }

                cpwd[i]='\0';
                if(strcmp(pwd ,cpwd)==0)
                {
                        cmdlcd(0x01);
                strlcd("PWD UPDATED");
                delay_ms(800);
                }
                else
                {
                        cmdlcd(0x01);
                        strlcd("WRONG ENTERED");
                        goto CONFIRM;
                }
        }

		
