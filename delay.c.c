#include"delay.h"

void delay_s(unsigned int dly)
{
	dly*=12000000;
	while(dly--);
}
void delay_ms(unsigned int dly)
{
	dly*=12000;
	while(dly--);
}
void delay_us(unsigned int dly)
{
	dly*=12;
	while(dly--);
}
