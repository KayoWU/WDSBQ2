/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : notify.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2019 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
	* BEEP TIM3 CHANNEL1 PWM Gerente
	* LED is TIM4 CH3 and CH4
  */
#ifndef __GUI_H__
#define __GUI_H__	
/* decleare */
typedef struct win window_def;
/* gui msg */
typedef struct gui_info
{
	/* pri_data */
	void * pri_data;
	/* size and pos */
	unsigned short x;
	unsigned short y;
	unsigned short x_size;
	unsigned short y_size;
	/* widget flags */
	unsigned short color0;
	/* unsigned color */
	unsigned short color1;
	/* unsigned color */
	unsigned short color2;	
	/* unsigned flag */
	unsigned short wflag;
	/* end */
}gui_info_def;
/* widget strucr def */
typedef struct widget
{
	/* common define */
	gui_info_def msg;
	/* draw methed */
	/* end of func */
}widget_def;
/* end if file */

/* public function */
void set_noload_point( unsigned short x , unsigned short y , unsigned int color );
unsigned short get_point( unsigned short x , unsigned short y );
/* from gui */
void gui_char(unsigned short x,unsigned short y,char num,unsigned char size,unsigned int color,unsigned int backcolor,unsigned char show_m);
void osc_l1_string(unsigned short x,unsigned short y,const char * str,unsigned int color,unsigned int backcolor,unsigned char show_m);
void draw_hz(const char * hzd,unsigned short x,unsigned short y,unsigned int color,unsigned int backcolor,unsigned char show_m);
/* end of files */

#endif













