#ifndef _LCD_H_
#define _LCD_H_
void write2pins(unsigned char ch);
void initlcd(void);
void cmdlcd(unsigned char cmd);
void charlcd(unsigned char ch);
void strlcd( char *str);
void int_lcd(int num);
#endif

