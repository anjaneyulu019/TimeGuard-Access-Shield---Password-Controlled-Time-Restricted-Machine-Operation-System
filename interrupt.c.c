#include<lpc21xx.h>
#include "lcd.h"
#include "lcd_defines.h"
#include "kpm.h"
#include "kpm_defines.h"
#include "rtc.h"
#include "rtc_defines.h"
#include "delay.h"
#include "mini.h"
#include "init.h"
#include "string.h"
extern char pwd[];
extern int login,logout;
extern char key;


////EDIT_YEARS.................../////////////////////////


void edit_year()
{
	int year,i;
	while(1)
	{
		year=0,i=0;
    cmdlcd(0x01);
    strlcd("CHANGE YEAR");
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
				year/=10;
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
					  i++;
					 year=year*10+(key-48);
						charlcd(key);
					}
				}
			}
		}
		if((year>=2025)&&(year<2050))
                {
                  YEAR=year;
									break;
                }
                else
                {
                    cmdlcd(0x01);
                    strlcd("YEAR MUST >2025");
									  cmdlcd(0xc0);
									  strlcd("YEAR MUST <2050");
                     delay_ms(1000);
                       
                }
							}
						}

						
						
						
						
  ///////////EDIT MONTH.................//////////////////////////////
						
						
void edit_month()
{
	int month,i;
	while(1)
	{	
      month=0,i=0;
      cmdlcd(0x01);
      strlcd("CHANGE MONTH");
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
					month/=10;
				}
			}
				else if(key=='=')
				{
					if(i>0)
					break;
				}
				else 
				{
					if(i<2)
					{
						if((key>=48)&&(key<=57))
						{
						 month=month*10+(key-48);
						i++;
							charlcd(key);
						}
					}
				}
			}
                if((month>0)&&(month<13))
                {
                        MONTH=month;
									break;
                }
                else
                {
                  cmdlcd(0x01);
                  strlcd("MONTH MUST >=1");
									cmdlcd(0xc0);
									strlcd("MONTH MUST <=12");						
                  delay_ms(1000);
               
								}
						
	}
	
}






////EDIT DAY................///////////////////

						
void edit_day()
{
	int day,i;
	while(1)
	{	
      day=0,i=0;
      cmdlcd(0x01);
      strlcd("CHANGE DAY");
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
					day/=10;
				}
			}
				else if(key=='=')
				{
					if(i>0)
					break;
				}
				else 
				{
					if(i<2)
					{
						if((key>=48)&&(key<=57))
						{
						 day=day*10+(key-48);
						  i++;
							charlcd(key);
						}
					}
				}
			}
                if((day>0)&&(day<31))
                {
                       DOM=day;
									break;
                }
                else
                {
                  cmdlcd(0x01);
                  strlcd("DAY MUST >=1");
									cmdlcd(0xc0);
									strlcd("DAY MUST <=31");						
                  delay_ms(1000);
                }

	}
			
}
	
///EDIT WEEK................//////////////////////////////////

void edit_week()
{
	int week,i;
	while(1)
	{
		week=0,i=0;
      cmdlcd(0x01);
      strlcd("CHANGE WEEK");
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
					week/=10;
				}
			}
				else if(key=='=')
				{
					if(i>0)
					break;
				}
				else 
				{
					if(i<1)
					{
						if((key>=48)&&(key<=57))
						{
						 week=week*10+(key-48);
						 i++;
							charlcd(key);
						}
					}
				}
			}
                if((week>=0)&&(week<7))
                {
                       DOW=week;
									break;
                }
                else
                {
                  cmdlcd(0x01);
                  strlcd("INCORRECT");
									cmdlcd(0xc0);
									strlcd("WEEK ENTERED");						
                  delay_ms(1000);
                }

	}
			
}
		
	

////EDIT HOURS.................//////////////////////////		
						
void edit_hour()
{       
int i,h;
        while(1)
         {
               i=0,h=0;
               cmdlcd(0x01);
                strlcd("ENTER HOUR");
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
									h/=10;
                }
                }
                else if(key=='=')
                  {
										if(i>0)
                   break;
                }          
                else
                {
                if(i<2)
                {
									if((key>=48)&&(key<=57))
									{
                        h=h*10+(key-48);
                        charlcd(key);
                        i++;
									}
                }               

                }
                }
                if(h>=0&&h<=24)
                {
                        HOUR=h;
                        break;
                }
                else
                {
                        cmdlcd(0x01);
                        strlcd("HOUR IS >24");
                        cmdlcd(0xc0);
                        strlcd("ENTER AGAIN");
                        delay_s(1);

                }
                }
                }
               
////EDIT MINTUTES.............//////

void edit_mintues()
{       
   int i,m;
	
        while(1)
        {
                i=0,m=0;
                cmdlcd(0x01);
                strlcd("ENTER MINTUES");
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
                m/=10;
                }
                }
                else if(key=='=')
                {
									if(i>0)
                break;
                }          
                else
                {
                if(i<2)
                {
									if((key>=48)&&(key<=57))
									{
                        m=m*10+(key-48);
                        charlcd(key);
                        i++;
									}
                }               
                }
                }
                if(m>=0&&m<=59)
                {
                    
                        MIN=m;
                        break;
                }
                else
                {
                        cmdlcd(0x01);
                        strlcd("MIN IS<0 &&>59");
                        cmdlcd(0xc0);
                        strlcd("ENTER AGAIN");
                        delay_s(1);
                }
        }
        }   



////EDIT TIME.......///////
void edit_time(void)
{
        while(1)
        {
        cmdlcd(0x01);
        cmdlcd(0x80);
					strlcd("1:HOUR 2:MIN");
        cmdlcd(0xc0);
					strlcd("3:DATE 4:EXIT:");
                key=keyscan();
                charlcd(key);
					      delay_ms(500);
                if(key=='1')
                {       edit_hour();
                }
                else if(key=='2')
                {
                edit_mintues();
                }
          
               else if(key=='3')
                {
                   date();
                }
								else
								{
									if(key=='4')
									{
										break;
									}
								}

        }
			}

///DATE EDIT..................///////
        void date(void)
        {
					
					while(1)
					{
					cmdlcd(0x01);
						strlcd("1:YE 2:MON 3:DAY");
					cmdlcd(0xc0);
					strlcd("4:WEEK 5:EXIT:");
					key=keyscan();
						charlcd(key);
						delay_ms(500);
						if(key=='1')
						{
							edit_year();
						}
						else if(key=='2')
						{
							edit_month();
						}
						else if(key=='3')
						{
							edit_day();
						}
						else if(key=='4')
						{
							edit_week();
						}
						else if(key=='5')
						{
							break;
						}
					}
				}
			
 ////EDIT PASSWORD..../////


        void edit_pwd()
				{  
                forgot();
                newpwd();
        }




	///EDIT LOGIN................//////////////////////
void edit_login()
{
	int log1,i;
	while(1)
	{
		log1=0,i=0;
		cmdlcd(0x01);
     strlcd("ENTER LOGIN");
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
					log1/=10;
				}
			}
			else if(key=='=')
			{
				if(i>0)
					break;
			}
			else 
			{
				if(i<2)
				{
					if((key>=48)&&(key<=57))
					{
					  i++;
					 log1=log1*10+(key-48);
						charlcd(key);
					}
				}
			}
		}
	      	if((log1>0)&&(log1<24))
					{
                 login=log1;
						break;
					}
            else
                {
                        cmdlcd(0x01);
                        strlcd("IMPOPER VALUE");
                        cmdlcd(0xc0);
                        strlcd("VALUE IS < 24");
                        delay_s(1);
                }
			  }
		}

		
					
		
	
	//////////EDIT LOGOUT................///////////////////////////////////
		
		
		void edit_logout()
{
	int log2,i;
	while(1)
	{
		log2=0,i=0;
		cmdlcd(0x01);
		cmdlcd(0x01);
     strlcd("ENTER LOGOUT");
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
					log2/=10;
				}
			}
			else if(key=='=')
			{
				if(i>0)
					break;
			}
			else 
			{
				if(i<2)
				{
					if((key>=48)&&(key<=57))
					{
					 i++;
					 log2=log2*10+(key-48);
						charlcd(key);
					}
				}
			}
		}
		if((log2>0)&&(log2<24))
					{
                 logout=log2;
						break;
					}
                else
                {
                        cmdlcd(0x01);
                        strlcd("IMPOPER VALUE");
                        cmdlcd(0xc0);
                          strlcd("VALUE IS < 24");
                        delay_s(1);
                }
			  }
		}

		
				
				
				
				

////EDIT LOGIN HOURS.....///////


        void edit_log()
        {
					int flag=0,flag1=0;
					while(1)
					{
					cmdlcd(0x10);
						cmdlcd(0x80);
					strlcd("1:LOGIN 2:LOGOUT");
					cmdlcd(0xc0);
				  strlcd("3:EXIT:");
					key=keyscan();
					charlcd(key);
						delay_ms(500);
					if(key=='1')
					{
						
						edit_login();
						flag=1;
					}
					else if(key=='2')
					{
						edit_logout();
						flag1=1;
					}
					else if(key=='3')
					{
						break;
					}
				}
					if((flag==1)||(flag1==1))
					{
						cmdlcd(0x01);
                strlcd("UPDATED");
                delay_s(1);
					}
				}
					

               











////INTERRUPT..../////




void myisr() __irq
{
        edit_menu();
        EXTINT=1<<0;
        VICVectAddr=0;
}


void interrupt(void)
{
        PINSEL1=1<<0;
        VICIntEnable|=1<<14;
        VICVectCntl0=(1<<5)|14;
        VICVectAddr0=(unsigned)myisr;
        EXTMODE=1<<0;
        //EXTPOLAR=0<<0;
}


////EDIT_MENU.....//////


void edit_menu()
{
        IOCLR0=1<<18;
        IOSET0=1<<18;
        //char key;
        cmdlcd(0x01);
        cmdlcd(0x80);
        strlcd("OPENED EDIT MENU");
        cmdlcd(0xc0);
        strlcd("SUCCESSFULLY");
        delay_s(1);
            if(password())
                {
                        while(1)
                        {
                        delay_s(1);
                        cmdlcd(0x01);
                        cmdlcd(0x80);
                        strlcd("1CLK 2PWD 3LOG");
                        cmdlcd(0xc0);
                                strlcd("4EXIT:");

                                key=keyscan();
                                charlcd(key);
													delay_ms(500);
                                if(key=='1')
                                {
                                        edit_time();

                                }
                                else if(key=='2')
                                {
                                        edit_pwd();

                                }
                                else if(key=='3')
																{
                                
                                        edit_log();

                                }
                                else 
																{
																	if(key=='4')
                                {
                                        break;
                                }
															}

														}   
													}												

                        IOCLR0=1<<18;
                      cmdlcd(0x01);
}

                                      									


