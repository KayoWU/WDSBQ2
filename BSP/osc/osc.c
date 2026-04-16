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
#include "osc.h"
#include "fos.h"
#include "string.h"
#include "osc_icon.h"
#include "bsp_nt35510_lcd.h"
#include "gui.h"
/* draw area defines */
static draw_area_def draw_area;
/* define some nes message */
static unsigned short EN,EM;
#if !HARDWARE_ACCEL_SUPPLY /* no use without hardware accel */
static unsigned short ENR,EMRR;
#endif
static int create_grid_data(void);
/* this param is for test that will be deleted soon */
static unsigned char grid_init_flag = 0;
/* 
	create grid_grobal_data 
	Computing grid data according to different resolutions 
*/
FOS_INODE_REGISTER("grid",osc_grid_heap_init,create_grid_data,0,4);
/* heap init */
static int osc_grid_heap_init(void)
{
	/* nothing to do */
	return FS_OK;
}
/* init */
static int grid_grobal_data(unsigned short width, unsigned short height)
{
	/* insc */
	width -= RIGHT_REMAIN_PIXEL;
	/* horizonal data Find the greatest common divisor for 5 and 10 */
	EN = ( width - LEFT_REMAIN_PIXEL - 2 ) / ( HORIZONTAL_GRID_TOTAL );
#if !HARDWARE_ACCEL_SUPPLY	
  /* The remaining pixels on the far right of the screen */
	ENR = width - LEFT_REMAIN_PIXEL - 1 - EN * (HORIZONTAL_GRID_TOTAL) - 1;
#endif
  /* for verital data Find the greatest common divisor for 5 and 8 */
	EM = ( height - TOP_REMAIN_PIXEL - 2 - BOTTOM_REMAIN_PIXEL ) / (VERTICAL_GRID_TOTAL);
  /* The remaining pixels on the far bottom of the screen */
#if !HARDWARE_ACCEL_SUPPLY	
	EMRR = height - EM * (VERTICAL_GRID_TOTAL) - TOP_REMAIN_PIXEL - 1 - 1;
#endif
	/* create ok or not */
	if( EN == 0 || EM == 0 )
	{
		/* oh no , feels not good , What seems to be the problem */
		return (-1);
	}
	/* set area data  , start pos */
	draw_area.start_pos_x = LEFT_REMAIN_PIXEL + 1;
	draw_area.start_pos_y = TOP_REMAIN_PIXEL + 1;
	draw_area.stop_pos_x  = LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL);
	draw_area.stop_pos_y = TOP_REMAIN_PIXEL  + 1 + EM * (VERTICAL_GRID_TOTAL);
	/* num grid of horizontal and vertical */
	draw_area.num_horizontal = HORIZONTAL_GRID_NUM;
	draw_area.num_vertical = VERTICAL_GRID_NUM;
	/* num pixel for all horizontal */
	draw_area.pixel_horizontal = LITTLE_GRIG_NUM * EN;
	draw_area.pixel_vertiacl = LITTLE_GRIG_NUM * EM;
	/* num of little grid */
	draw_area.little_grid = LITTLE_GRIG_NUM;
	/* total pixel */
	draw_area.total_pixel_h = HORIZONTAL_GRID_NUM * LITTLE_GRIG_NUM * EN;
	draw_area.total_pixel_v = VERTICAL_GRID_NUM * LITTLE_GRIG_NUM * EM;
	/* endding */
	return 0; // OK
}
/* get grid data struct for other apps and threads */
draw_area_def * get_draw_area_msg(void)
{
  /* create init or not */
	if( grid_init_flag == 0 )
	{
		/* reinit */
		return (draw_area_def *)(0) ; // not init yet 
	}
	/* return bat */
	return &draw_area;
}
/* create grid data */
static int create_grid_data(void)
{	
	/* unsigned */
	unsigned short wid_t,hei_t;
  /* get gui dev */

	/* get msg */
	wid_t = LCD_WIDTH;
	hei_t = LCD_HEIGHT;
	/* set grid data */
	int ret = grid_grobal_data( wid_t , hei_t );
	/* ok or not */
	if( ret != 0 )
	{
		/* oh no , feels not good , What seems to be the problem */
		return FS_ERR;		
	}
  /* sraw */
#if HARDWARE_ACCEL_SUPPLY
	/* clear all area with one color */
	win->dev->clear_display_dev(COLOR_BACK_GROUND);
	/* if doesn't has the hardware accel */
#else
	for (unsigned int j = 0; j < hei_t; j++)
	{
		for (int i = 0; i < LEFT_REMAIN_PIXEL; i++)
		{
			set_noload_point( i, j, COLOR_BACK_GROUND);
		}

		for (int i = 0; i < ENR + RIGHT_REMAIN_PIXEL; i++)
		{
			set_noload_point( i + LEFT_REMAIN_PIXEL + EN * (HORIZONTAL_GRID_TOTAL) +1 +1, j, COLOR_BACK_GROUND);
		}
	}
  /* draw other grid data */
	for (unsigned int j = 0; j < wid_t; j++)
	{
		for (int i = 0; i < TOP_REMAIN_PIXEL; i++)
		{
			set_noload_point( j, i, COLOR_BACK_GROUND);
		}
    /* draw other grid data */
		for (int i = 0; i < EMRR - 1; i++)
		{
			set_noload_point( j, i + TOP_REMAIN_PIXEL + 1 + 1 + 1 + EM * (VERTICAL_GRID_TOTAL), COLOR_BACK_GROUND);
		}
	}
#endif
/* create the data area background color */
#if HARDWARE_ACCEL_SUPPLY
/* full the rect area with some color */
  win->dev->fill_rect(LEFT_REMAIN_PIXEL + 1,TOP_REMAIN_PIXEL + 1,
	               LEFT_REMAIN_PIXEL + EN * (HORIZONTAL_GRID_TOTAL) , 
								 TOP_REMAIN_PIXEL  + EM * (VERTICAL_GRID_TOTAL),COLOR_GRID_AREA_BG);
#else
#if 1
	for (int j = 0; j < EN * (HORIZONTAL_GRID_TOTAL) ; j++)
	{
		for (int i = 0; i < EM * (VERTICAL_GRID_TOTAL) + 1 ; i++)
		{
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + j, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_AREA_BG);
		}
	}
#endif
#endif
  /* draw other grid data */
	for(int j = 0 ; j < ( VERTICAL_GRID_NUM + 1 ); j++ )
	{
		for (int i = 0 ; i < ( HORIZONTAL_GRID_TOTAL + 1 ); i++ )
		{
			set_noload_point(  LEFT_REMAIN_PIXEL + 1 + i * EN, TOP_REMAIN_PIXEL + 1 + j * EM * LITTLE_GRIG_NUM , COLOR_GRID_POINT);
		}
	}
  /* draw other grid data */
	for( int j = 0 ; j < ( HORIZONTAL_GRID_NUM + 1 ) ; j++ )
	{
		for (int i = 0 ; i < (VERTICAL_GRID_TOTAL + 1); i++ )
		{
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + j * EN * LITTLE_GRIG_NUM , TOP_REMAIN_PIXEL + 1 + i * EM, COLOR_GRID_POINT);
		}
	}
  /* draw other grid data */
	for( int i = 0 ; i < EN * ( HORIZONTAL_GRID_TOTAL ) ; i++ )
	{
	  /* draw other grid data */ 
		set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL , COLOR_GRID_POINT);
    /* draw other grid data */
		if( ( i % EN ) == 0 )
		{
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 2, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 5, COLOR_GRID_POINT);
		}
	}
  /* draw other grid data */
	for( int i = 0 ; i < EN * (HORIZONTAL_GRID_TOTAL); i++)
	{
		set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 1 + EM * (VERTICAL_GRID_TOTAL) + 1, COLOR_GRID_POINT);
    /* draw other grid data */
		if (((i % EN)) == 0 )
		{
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 1 + EM * (VERTICAL_GRID_TOTAL) + 1 - 3, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 1 + EM * (VERTICAL_GRID_TOTAL) + 1 - 6, COLOR_GRID_POINT);
		}
	}
  /* draw other grid data */
	for( int i = 0 ; i < EM * (VERTICAL_GRID_TOTAL) + 1; i++)
	{
		/* draw other grid data */
		set_noload_point( LEFT_REMAIN_PIXEL , TOP_REMAIN_PIXEL + 1  + i, COLOR_GRID_POINT);
		set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL) , TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
		/* draw other grid data */
		if((( i % EM )) == 0 )
		{
			/* draw other grid data */
			set_noload_point( LEFT_REMAIN_PIXEL + 2, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 5, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
			/* draw other grid data */
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL) - 2 , TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL) - 5, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
		}
	}
  /* draw other grid data */
	for( int i = 0; i < EN * (HORIZONTAL_GRID_TOTAL); i++)
	{
		/* draw other grid data */
		set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 1 + EM * (VERTICAL_GRID_TOTAL / 2), COLOR_GRID_POINT);
    /* draw other grid data */
		if( ( (i % EN) ) == 0)
		{
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 1 + EM * (VERTICAL_GRID_TOTAL / 2) - 2, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 1 + EM * (VERTICAL_GRID_TOTAL / 2) - 5, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 1 + EM * (VERTICAL_GRID_TOTAL / 2) + 1, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + i, TOP_REMAIN_PIXEL + 1 + EM * (VERTICAL_GRID_TOTAL / 2) + 4, COLOR_GRID_POINT);
		}
	}
  /* draw other grid data */
	for (int i = 0; i < EM * (VERTICAL_GRID_TOTAL) + 1; i++)
	{
		/* draw other grid data */
		set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL / 2), TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
    /* draw other grid data */
		if (((i % EM)) == 0)
		{
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL / 2) - 2, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL / 2) - 5, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL / 2) + 1, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL / 2) + 4, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
		}
    /* draw other grid data */
		if (((i % (EM * LITTLE_GRIG_NUM))) == 0)
		{
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL / 2) - 8, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
			set_noload_point( LEFT_REMAIN_PIXEL + 1 + EN * (HORIZONTAL_GRID_TOTAL / 2) + 7, TOP_REMAIN_PIXEL + 1 + i, COLOR_GRID_POINT);
		}
	}
  /* draw other grid data */
	set_noload_point( LEFT_REMAIN_PIXEL , TOP_REMAIN_PIXEL , COLOR_GRID_POINT);
	set_noload_point( LEFT_REMAIN_PIXEL, TOP_REMAIN_PIXEL + EM * (VERTICAL_GRID_TOTAL) + 1 + 1, COLOR_GRID_POINT);
	set_noload_point( LEFT_REMAIN_PIXEL + EN * (HORIZONTAL_GRID_TOTAL) + 1, TOP_REMAIN_PIXEL, COLOR_GRID_POINT);
	set_noload_point( LEFT_REMAIN_PIXEL + EN * (HORIZONTAL_GRID_TOTAL) + 1, TOP_REMAIN_PIXEL + EM * (VERTICAL_GRID_TOTAL) + 1 + 1, COLOR_GRID_POINT);
	/* create the title */
	/* for test */
#if 0
  /* draw other grid data */
	double sin_x = 0;
	/* sinx */
	for( int i = 0 ; i < 50 ; i ++ )
	{
	 double te = 15 * sin( sin_x ) + 15;

		short tm = (short)( te );

		double tce = 15 * cos( sin_x ) + 15;

		short tcm = (short)( tce );

		set_noload_point(  i , tm + 5, COLOR_CH1);

		set_noload_point(  i , tcm  + 5, COLOR_CH2);

		sin_x += (6.28) / (double)(50.0f) * 3;
		
	}
#endif
	/* set the flag */
	grid_init_flag = 1;
	/* end of func */	
	return FS_OK;
}
/* draw a chown */
void osc_draw_base_arrow_noload(unsigned short pos_y)
{
	/* chn */
	unsigned short color = COLOR_CH1;
	const unsigned char * chnn = gImage_ch1_arrow;
	/* set dfd */
	static unsigned short y_pox_now = 0xffff;
	/* set param */
	unsigned short xs = 19;
	/* yow */
	unsigned short yow = ( xs % 8 ) ? ( xs / 8 + 1 ) : ( xs / 8 );
	/* clear first */
	if( y_pox_now != 0xffff )
	{
		/* need clear */
		for( int i = 0 ; i < 12 ; i ++ )
		{
			/* unsigned char */
			for( int j = 0 ; j < xs ; j ++ )
			{
				set_noload_point(j , y_pox_now + i ,COLOR_BACK_GROUND);
			}
		}
	}
	/* 0 , 1 , 2 , 5 */
	for( int i = 0 ; i < 12 ; i ++ )
	{
		/* unsigned char */
		for( int j = 0 ; j < xs ; j ++ )
		{
			/* show */
			if( !(( chnn[ i*yow + j / 8 ] << (j % 8)) & 0x80) )
			{
				set_noload_point(j , pos_y + i ,color);
			}
		}
	}
	/* update the pos */
	y_pox_now = pos_y;
	/* end */
}
/* draw group win */
void osc_draw_group_win(widget_def * win)
{
	/* size and corner dis */
	const unsigned short mod0 = 0x0364;
	const unsigned short mod1 = 0x4630;
	const unsigned short mod2 = 0x0C62;
	const unsigned short mod3 = 0x26C0;
  /* calutie and ending pos */
	unsigned short  pos_x = win->msg.x , pos_y = win->msg.y;
  /* calutie and ending pos */
	unsigned short pos_x_end = win->msg.x_size , pos_end_y = win->msg.y_size;
  /* at circle mode create gui */
	for( int i = 0 ; i < pos_end_y - 2 ; i ++ )
	{
		for( int j = 0 ; j < pos_x_end - 2 ; j ++ )
		{
			if( i == 0 && j == 0 )
			{
			}
			else if( i == 0 && (j == pos_x_end - 2 - 1) )
			{

			}
			else if( (i == pos_end_y - 2 - 1) && j == 0 )
			{

			}
			else if( (i == pos_end_y - 2 - 1) && (j == pos_x_end - 2 - 1) )
			{
			}
			else
			{
				/* check */
				if( win->msg.wflag & 0x1 )
				{
					/* check half */
					if( i < ( pos_end_y - 2 ) / 2 )
					{
						set_noload_point( j + pos_x + 1 ,pos_y + i + 1,win->msg.color0);
					}
					else
					{
						set_noload_point( j + pos_x + 1 ,pos_y + i + 1,win->msg.color2);
					}
				}
				else
				{
					set_noload_point( j + pos_x + 1 ,pos_y + i + 1,win->msg.color0);
				}
			}
		}
	}
  /* corner size */
	for( int i = 0 ; i < 16 ; i ++ )
	{
		/* left */
		if( ( mod0  << i ) & 0x8000 )
		{
			set_noload_point( i % 4 + pos_x ,i / 4 + pos_y,win->msg.color1);
		}
		/* left down */
		if( ( mod1  << i ) & 0x8000 )
		{
			set_noload_point( i % 4 + pos_x ,i / 4 + pos_y + pos_end_y - 4 ,win->msg.color1);
		}
    /* right up */
		if( ( mod2  << i ) & 0x8000 )
		{
			set_noload_point( i % 4 + pos_x + pos_x_end - 4 ,i / 4 + pos_y,win->msg.color1);
		}
		/* right down */
		if( ( mod3  << i ) & 0x8000 )
		{
			set_noload_point( i % 4 + pos_x + pos_x_end - 4 ,i / 4 + pos_y + pos_end_y - 4,win->msg.color1);
		}
	}
	/* line up and down */
	for( int i = 0 ; i < pos_x_end - 8 ; i ++ )
	{
		set_noload_point(pos_x + 4 + i , pos_y , win->msg.color1);
		set_noload_point(pos_x + 4 + i , pos_y + pos_end_y - 1, win->msg.color1);
	}
  /* line left and right */
	for( int i = 0 ; i < pos_end_y - 8 ; i ++ )
	{
		set_noload_point(pos_x , pos_y + 4 + i , win->msg.color1);
		set_noload_point(pos_x + pos_x_end - 1, pos_y + 4 + i , win->msg.color1);
	}	
/* end of files */
}
/* void create fifo pos */
void osc_draw_fifo_ui(widget_def * win)
{
	/* pos */
	unsigned short x = win->msg.x + 5;
	unsigned short y = win->msg.y + win->msg.y_size / 2;
	/* size */
	unsigned short x_size = win->msg.x_size - 10;
	/* show */
	for( int i = 0 ; i < x_size ; i ++ )
	{
		/* draw point */
		set_noload_point(x + i , y,COLOR_FIFO_LINE);
	}
	/* show arrow */
}
/* show fifo arrow */
void osc_draw_fifo_rect_ui(widget_def * win,unsigned short start_x , unsigned short stop_x)
{
	const unsigned char shape_0[11] = {0xF0,0x80,0x80,0x80,0x00,0x00,0x00,0x80,0x80,0x80,0xF0};
	const unsigned char shape_1[11] = {0xF0,0x10,0x10,0x10,0x00,0x00,0x00,0x10,0x10,0x10,0xF0};
	/* show */
	unsigned short start_y = win->msg.y + win->msg.y_size / 2 - 5;
	/* ads */
	start_x += win->msg.x;
	stop_x += win->msg.x;
	/* show */
	for( int i = 0 ; i < 11 ; i ++ )
	{
		/* pox */
		for( int j = 0 ; j < 4 ; j ++ )
		{
			/* check */
			if( ( shape_0[i] << j ) & 0x80 )
			{
				set_noload_point(start_x + j , start_y + i , COLOR_FIFO_RECT);
			}
			/* stop y */
			/* check */
			if( ( shape_1[i] << j ) & 0x80 )
			{
				set_noload_point(stop_x + j , start_y + i , COLOR_FIFO_RECT);
			}			
		}
	}
}


void mycreate_grid_data(void)
{
	create_grid_data();
}



























