#include "lcd.h"
#include "fonts.h"
#include "bsp_nt35510_lcd.h"
#include <stdio.h>
#include "key.h"
struct lcd_paras lcd_para={0,100,1.5,10,0,0};
void lcd_pro(void)
{
	char test[20];
	
	sprintf(test,"  Signal Generator");
	NT35510_DispStringLine_EN(LINE(0),(char *)test);
	switch(lcd_para.wave)
	{
		case 0:
				sprintf(test,"  Wave:Sine");
				NT35510_DispStringLine_EN(LINE(2),(char *)test);
		
				sprintf(test,"  Fre:%lluHz",lcd_para.fre);
				NT35510_DispStringLine_EN(LINE(3),(char *)test);
		
				sprintf(test,"  Amp:%.2fV",lcd_para.amp);
				NT35510_DispStringLine_EN(LINE(4),(char *)test);
		
				break;
		case 1:
				sprintf(test,"  Wave:Square");
				NT35510_DispStringLine_EN(LINE(2),(char *)test);
		
				sprintf(test,"  Fre:%lluHz",lcd_para.fre);
				NT35510_DispStringLine_EN(LINE(3),(char *)test);
		
				sprintf(test,"  Amp:%.2fV",lcd_para.amp);
				NT35510_DispStringLine_EN(LINE(4),(char *)test);
		
				sprintf(test,"  Duty:%d%%",lcd_para.duty);
				NT35510_DispStringLine_EN(LINE(5),(char *)test);
		
				break;
		case 2:
				sprintf(test,"  Wave:Sawtooth");
				NT35510_DispStringLine_EN(LINE(2),(char *)test);
		
				sprintf(test,"  Fre:%lluHz",lcd_para.fre);
				NT35510_DispStringLine_EN(LINE(3),(char *)test);
		
				sprintf(test,"  Amp:%.2fV",lcd_para.amp);
				NT35510_DispStringLine_EN(LINE(4),(char *)test);
				break;
		case 3:
				sprintf(test,"  Wave:Triangle");
				NT35510_DispStringLine_EN(LINE(2),(char *)test);
		
				sprintf(test,"  Fre:%lluHz",lcd_para.fre);
				NT35510_DispStringLine_EN(LINE(3),(char *)test);
		
				sprintf(test,"  Amp:%.2fV",lcd_para.amp);
				NT35510_DispStringLine_EN(LINE(4),(char *)test);
				break;
	}
	if(lcd_para.autoadd_flag==1&&flag==0)
	{
		sprintf(test,"  AutoAdd_ON  ");
		NT35510_DispStringLine_EN(LINE(7),(char *)test);
	}
	if(lcd_para.autoadd_flag==0&&flag==0)
	{
		sprintf(test,"  AutoAdd_Off");
		NT35510_DispStringLine_EN(LINE(7),(char *)test);
	}	
	
	
		
	
			
}
