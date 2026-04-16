#include "disp.h"
#include "bsp_nt35510_lcd.h"
#include "signal.h"
int y_div= LCD_short/2/12;
int x_div= SIZE_ARR_Y/10;
extern uint8_t y[];

float v_top=12;

extern int8_t X_mode;
extern int8_t Y_mode;

uint8_t last_y[SIZE_ARR_Y];

void interface_init(void)
{
	LCD_SetBackColor(WHITE);
	NT35510_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);
	grid();
}
char text[20];
void grid(void)
{
	LCD_SetTextColor(BLUE2);
	NT35510_DrawLine(LCD_long-SIZE_ARR_Y+1,LCD_short/2,LCD_long-1,LCD_short/2);
	LCD_SetTextColor(BLACK);
	NT35510_DrawLine(LCD_long-SIZE_ARR_Y,0,LCD_long-SIZE_ARR_Y,LCD_short);
	
	for(int i=1;i<=12;i++)
	{
		LCD_SetTextColor(GREY);
		NT35510_DrawLine(0,LCD_short/2+i*y_div,LCD_long-1,LCD_short/2+i*y_div);
		NT35510_DrawLine(0,LCD_short/2-i*y_div,LCD_long-1,LCD_short/2-i*y_div);
	}
	for(int i=1;i<=10;i++)
	{
		LCD_SetTextColor(GREY);
		NT35510_DrawLine(LCD_long-SIZE_ARR_Y+i*x_div,0,
										 LCD_long-SIZE_ARR_Y+i*x_div,LCD_short-1);
	}
	
}

int x1,x2;
void plot_dot(void)
{
	for(int x=0;x<SIZE_ARR_Y;x++)
	{
		x1=x+LCD_long-SIZE_ARR_Y+1;
		LCD_SetTextColor(WHITE);
		NT35510_SetPointPixel(x1,last_y[x]);
		LCD_SetTextColor(RED);
		NT35510_SetPointPixel(x1,y[x]);
	}
}


void plot_line(void)
{
	for(int x=0;x<SIZE_ARR_Y;x++)
	{
		x1=x+1+LCD_long-SIZE_ARR_Y;
		x2=x1+1;
		LCD_SetTextColor(WHITE);
		NT35510_DrawLine(x1,last_y[x],x2,last_y[x+1]);
		LCD_SetTextColor(RED);
		NT35510_DrawLine(x1,y[x],x2,y[x+1]);
	}
}

void y_ruler()
{
	LCD_SetTextColor(BLACK);

	if(Y_mode==1)
	{
		sprintf(text,"12V");
		NT35510_DispStringLine_EN(LINE(0),(char *)text);
		sprintf(text,"0V");
		NT35510_DispStringLine_EN(LINE(4),(char *)text);
		sprintf(text,"-12V");
		NT35510_DispStringLine_EN(LINE(9),(char *)text);
	}
	else if(Y_mode==5)
	{
		sprintf(text,"1.2V");
		NT35510_DispStringLine_EN(LINE(0),(char *)text);
		sprintf(text,"0.0V");
		NT35510_DispStringLine_EN(LINE(4),(char *)text);
		sprintf(text,"-1.2V");
		NT35510_DispStringLine_EN(LINE(9),(char *)text);
	}

}


void x_ruler(void)
{
	LCD_SetTextColor(YELLOW);
	
	if(X_mode==0)
	{
		sprintf(text,"0.1s");
	}
	else if(X_mode==1)
	{
		sprintf(text,"0.5s");
	}
	
	
	NT35510_DispStringLine_EN(LINE(5),(char *)text);
	
}

double osc_fre=1;
void mesure(void)
{
//	LCD_SetTextColor(GREEN);
	
	osc_fre=get_fre();
	if(osc_fre<1000)
	{
		sprintf(text,"%.2lfHz    ",osc_fre);
	}
	else if(osc_fre<1000000)
	{
		sprintf(text,"%.2lfkHz   ",osc_fre/1000);
	}
	else 
	{
		sprintf(text,"%.2lfMHz   ",osc_fre/1000000);
	}
	
	
	NT35510_DispStringLine_EN(LINE(7),(char *)text);


}
