#include<lpc21xx.h>
#include "kpm_defines.h"
#include "kpm.h"
#include "delay.h"
int kpmlut[4][4]={
	 {'1','2','3','4'},{'5','6','7','8'},{'9','0','*','#'},{'A','B','-','='}};
		

	//// INITIALISATION KEYPAD.....////
void Init_kpm()
{
	IODIR1|=15<<ROW0;
}



//////  COLUMN SCAN....////

int colscan(void)
{
	int status;
	status=(((IOPIN1>>COL0)&15)<15)?0:1;
	return status;
}



////ROW CHECK....////

int rowcheck(void)
{
	int r;
	for(r=0;r<=3;r++)
	{
		IOSET1=15<<ROW0;
		IOCLR1=1<<(ROW0+r);
		if(colscan()==0)
		{
			break;
		}
	}
	IOCLR1=15<<ROW0;
	return r;
}



////  COLUMN CHECK.....///////
int colcheck(void)
{
	int c;
	for(c=0;c<4;c++)
	{
		if(((IOPIN1>>(COL0+c))&1)==0)
		{
			break;
		}
	}
	return c;
}



///KEYSCAN FUNCTION....////

int keyscan(void)
{
	int r,c;
	char keyv;
	Init_kpm();
	while(colscan());
	r=rowcheck();
	c=colcheck();
	keyv=kpmlut[r][c];
	while(colscan()==0);
	delay_ms(100);
	return keyv;
}
