/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "fos.h"
#include "osc.h"
#include "bsp_nt35510_lcd.h"
#include "gui.h"
#include "osc_param.h"
#include "osc_ui.h"
/* function declare */
static int osc_create_ui(void);
static int osc_ui_heap_init(void);
/* Private includes ----------------------------------------------------------*/
FOS_INODE_REGISTER("osc_ui",osc_ui_heap_init,osc_create_ui,0,5);
/* top group win */
static widget_def wid_top[4];
static widget_def wid_right[7];
/* right menu */
const char * right_item_tab[7] = {"耦合","方式","边沿","垂直","时间","数学","版本"};
/* measure tab */
/* heap init */
static int osc_ui_heap_init(void)
{
	/* nothing to do */
	return FS_OK;
}
/* static */
static void osc_ui_cal_top_wid(void)
{
	/* cost */
	const unsigned short x_size_dt[4] = {60,60,200,84};
	/* x_size_t */
	unsigned short x_size_t = 2; 
	/* loop */
	for( int i = 0 ; i < 4 ; i ++ )
	{
		/* set y */
		wid_top[i].msg.y = 1;
		/* set y size */
		wid_top[i].msg.y_size = 18;
		/* set x pox */
		wid_top[i].msg.x = x_size_t;
		/* set x size */
		wid_top[i].msg.x_size = x_size_dt[i];
		/* sdfe */
		x_size_t += wid_top[i].msg.x_size + 5;
		/* color */
		wid_top[i].msg.color0 = COLOR_GROUP_BG;
		wid_top[i].msg.color1 = COLOR_GROUP_LINE;
		/* wid top */
		wid_top[i].msg.wflag = 0;
		/* show */
		osc_draw_group_win(&wid_top[i]);
	}
	/* show fifo pos */
	osc_draw_fifo_ui(&wid_top[2]);
	osc_draw_fifo_rect_ui(&wid_top[2],15,40);
}
/* static */
static void osc_ui_right_win(void)
{
	/* leng */
	unsigned short leng = sizeof(wid_right) / sizeof(wid_right[0]);
	/* for */
	for( int i = 0 ; i < leng ; i ++ )
	{
		/* check */
		wid_right[i].msg.x = LCD_WIDTH - 1 - 52;
		/* size */
		wid_right[i].msg.x_size = 50;
		wid_right[i].msg.y_size = 40;
		/* y */
		wid_right[i].msg.y = 2 + ( 40 + 2 ) * i;
		/* color */
		wid_right[i].msg.color0 = COLOR_GROUP_RECT_BG;
		wid_right[i].msg.color1 = COLOR_GROUP_RECT_LINE;		
		wid_right[i].msg.color2 = COLOR_GROUP_BG;
		/* half */
		wid_right[i].msg.wflag = 0x1;
		/* show */
		osc_draw_group_win(&wid_right[i]);	
    /* test */
		const char * hz_t = right_item_tab[i];
		/* show */
		draw_hz(&hz_t[0],wid_right[i].msg.x + 8,wid_right[i].msg.y + 2 , COLOR_CHAR , COLOR_GROUP_RECT_BG , 1);
		draw_hz(&hz_t[2],wid_right[i].msg.x + 8 + 16 + 2,wid_right[i].msg.y + 2 , COLOR_CHAR , COLOR_GROUP_RECT_BG , 1);
	}
	/* for test */
	osc_ui_set_dcac(0);
	osc_ui_set_trig_type(0);
	osc_ui_set_trig_edge(0);
	osc_ui_v_str("10.23");
//	osc_ui_t_offset_str("0.00u");
	osc_ui_t_offset_str("10kHz");
	osc_ui_version_str("V1.23");
	osc_ui_math_swi(0);
}
/* init */
static int osc_create_ui(void)
{
	/* get msg */
	draw_area_def * area = get_draw_area_msg();
	/* rest */
	osc_draw_base_arrow_noload(area->start_pos_y + area->total_pixel_v / 2 - 6);
#if 0 /* string show test */
	osc_l1_string(0,0,"OSC506-TEST",0xFFFF,COLOR_BACK_GROUND,1);
#endif
	osc_ui_cal_top_wid();
	osc_ui_right_win();
	/* es */
	return FS_OK;
}
/* show text */
void osc_show_wid_text(widget_def * wid,char * str)
{
	/* set addr */
	unsigned short x = wid->msg.x + 10;
	unsigned short y = wid->msg.y + 1;
	/* show */
	osc_l1_string(x,y,str,0xFFFF,COLOR_GROUP_BG,1);
}
/* show vol scale text */
void osc_show_vol_scale_text(char * str)
{
	osc_show_wid_text(&wid_top[1],str);
}
/* show scan time text */
void osc_show_scan_time_text(char * str)
{
	osc_show_wid_text(&wid_top[3],str);
}
/* show run or stop or wait */
void osc_show_rsw(unsigned char sta)
{
  /* case sta */
	switch(sta)
	{
		/* start */
		case OSC_RUN:
			/* set */
			osc_show_wid_text(&wid_top[0],"RUN  ");
			/* end */
			break;
		case OSC_STOP:
			/* set */
			osc_show_wid_text(&wid_top[0],"STOP ");
			/* end */		
			break;
		case OSC_WAIT:
			/* set */
			osc_show_wid_text(&wid_top[0],"Wait ");
			/* end */		
			break;
		case OSC_ARMED:
			/* set */
			osc_show_wid_text(&wid_top[0],"Armed");
			/* end */		
			break;
		case OSC_TRIGD:
			/* set */
			osc_show_wid_text(&wid_top[0],"TRIGD");
			/* end */		
			break;
		default :
			/* set */
			osc_show_wid_text(&wid_top[0],"XXXXX");
			/* end */		
			break;
	}
}
/* show bottom str */
void osc_show_bottom_str(widget_def * wid,char * str)
{
	/* set addr */
	unsigned short x = wid->msg.x + 5;
	unsigned short y = wid->msg.y + wid->msg.y_size / 2 + 2 ;
	/* show */
	osc_l1_string(x,y,str,0xFFFF,wid->msg.color2,1);	
}
/* set DC or AC */
void osc_ui_set_dcac(unsigned char dcac)
{
	/* set addr */
	unsigned short x = wid_right[0].msg.x + 16;
	unsigned short y = wid_right[0].msg.y + wid_right[0].msg.y_size / 2 + 2 ;
	/* if check */
	if( dcac == DCAC_DC )
	{
		/* DC */
		osc_l1_string(x,y,"DC",0xFFFF,wid_right[0].msg.color2,1);
		/* set GPIO PINS */
		/* end */
	}
	else
	{
		/* AC */
		osc_l1_string(x,y,"AC",0xFFFF,wid_right[0].msg.color2,1);
		/* set GPIO PINS */
		
		/* end */
	}
}
/* set DC or AC */
void osc_ui_set_trig_type(unsigned char trty)
{
	/* set addr */
	unsigned short x = wid_right[1].msg.x + 8;
	unsigned short y = wid_right[1].msg.y + wid_right[1].msg.y_size / 2 + 2;
	/* if check */
	if( trty == TRIG_TYPE_AUTO )
	{
		draw_hz("自",x,y, COLOR_CHAR , wid_right[1].msg.color2 , 1 );
		draw_hz("动",x + 16 + 2,y, COLOR_CHAR , wid_right[1].msg.color2 , 1 );		
	}
	else if( trty == TRIG_TYPE_NORMAL )
	{
		draw_hz("正",x,y, COLOR_CHAR , wid_right[1].msg.color2 , 1 );
		draw_hz("常",x + 16 + 2,y, COLOR_CHAR , wid_right[1].msg.color2 , 1 );		
	}
	else if( trty == TRIG_TYPE_SINGLE )
	{
		draw_hz("单",x,y, COLOR_CHAR , wid_right[1].msg.color2 , 1 );
		draw_hz("次",x + 16 + 2,y, COLOR_CHAR , wid_right[1].msg.color2 , 1 );		
	}
	else
	{
		/* error */
	}
}
/* set edge */
void osc_ui_set_trig_edge(unsigned char edge)
{
	/* set addr */
	unsigned short x = wid_right[2].msg.x + 8;
	unsigned short y = wid_right[2].msg.y + wid_right[2].msg.y_size / 2 + 2;
	/* if check */
	if( edge == TRIG_EDGE_RISING )
	{
		draw_hz("上",x,y, COLOR_CHAR , wid_right[2].msg.color2 , 1 );
		draw_hz("升",x + 16 + 2,y, COLOR_CHAR , wid_right[2].msg.color2 , 1 );		
	}
	else if( edge == TRIG_EDGE_FALLING )
	{
		draw_hz("下",x,y, COLOR_CHAR , wid_right[2].msg.color2 , 1 );
		draw_hz("降",x + 16 + 2,y, COLOR_CHAR , wid_right[2].msg.color2 , 1 );		
	}
	else
	{
		/* error */
	}
}
/* show vertical vol value */
void osc_ui_v_str(char * str)
{
	osc_show_bottom_str(&wid_right[3],str);
}
/* show time offset */
void osc_ui_t_offset_str(char * str)
{
	osc_show_bottom_str(&wid_right[4],str);
}
/* show software version */
void osc_ui_version_str(char * str)
{
	osc_show_bottom_str(&wid_right[6],str);
}
/* show math */
void osc_ui_math_swi(unsigned char math_swi)
{
	/* check */
	if( math_swi )
	{
		/* open */
		osc_show_bottom_str(&wid_right[5]," FFT");
	}
	else
	{
		/* off */
		osc_show_bottom_str(&wid_right[5]," OFF");
	}
}

void myosc_create_ui(void)
{
	osc_create_ui();
}















