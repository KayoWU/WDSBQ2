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
#include "gui.h"
#include "osc_key.h"
#include "osc_gpio.h"
#include "osc_tim.h"
#include "osc_dac.h"
#include "osc_cfg.h"
/* Private includes ----------------------------------------------------------*/
FOS_INODE_REGISTER("osc_key",osc_key_heap_init,osc_key_config,0,6);
/* test param */
static unsigned short offset_v = 1000;
/* heap init */
static int osc_key_heap_init(void)
{
	/* nothing to do */
	return FS_OK;
}
/* init */
static int osc_key_config(void)
{
	/* nothing to do */
	return FS_OK;
}
/* osc key task */
void osc_key_thread(void)
{
	/* flags */
	static unsigned char key_flag_0 = 0;
	static unsigned char key_long_press_flag = 0;
	static unsigned int key_t_us = 0;
	static int key_id_rev;
	/* read key */
	int key_id = key_id = osc_read_key_id();
	/* check */
	if( key_id != FS_ERR )
	{
		/* once */
		if( key_flag_0 == 0 )
		{
			/* get timestamp */
			key_t_us = sys_time_us();
			/* set flag */
			key_flag_0 = 1;
			/* set rev */
			key_id_rev = key_id;
		}
		/* check long press */
		if( sys_time_us() - key_t_us > 300*1000 )//500ms
		{
			/* long press . set flag first */
			key_long_press_flag = 1;
			/* to do the function */
			osc_run_key_callbacks(1,key_id_rev);
			/* end of long press */
		}
	}
	else
	{
		/* once */
		if( key_flag_0 == 1 )
		{
			/* clear flag */
			key_flag_0 = 0;	
			/* check click */
      if( key_long_press_flag == 0 )
			{
				/* to do the click function */
				osc_run_key_callbacks(0,key_id_rev);
				/* end of click */
			}				
			/* clean */
			key_long_press_flag = 0;
		}
	}
}
/* key callback */
/* auto */
void osc_key_auto_click(void)
{
	
}
/* long */
void osc_key_auto_long(void)
{
	
}
/* save */
void osc_key_save_click(void)
{
	
}
/* long */
void osc_key_save_long(void)
{
	
}
/* menu */
void osc_key_menu_click(void)
{
	
}
/* long */
void osc_key_menu_long(void)
{
	
}
/* run */
void osc_key_run_click(void)
{
	
}
/* long */
void osc_key_run_long(void)
{
	
}
/* up */
void osc_key_up_click(void)
{
	osc_set_vol_scale(0);
}
/* long */
void osc_key_up_long(void)
{
	
}
/* down */
void osc_key_down_click(void)
{
	osc_set_vol_scale(1);
}
/* long */
void osc_key_down_long(void)
{
	
}
/* left */
void osc_key_left_click(void)
{
	osc_scan_time_scale(0);
}
/* long */
void osc_key_left_long(void)
{
	
}
/* right */
void osc_key_right_click(void)
{
	osc_scan_time_scale(1);
}
/* long */
void osc_key_right_long(void)
{
	
}
/* VPOS+ */
void osc_key_vpos_up_click(void)
{
	/* click */
	if( offset_v < 2500 )
	{
		offset_v += 10;
		/* set */
		osc_set_offset(offset_v);
	}	
}
/* long */
void osc_key_vpos_up_long(void)
{
	static unsigned int time_step = 0;
	/* get time */
	if( sys_time_us() - time_step < 1 * 1000 )
	{
		return;
	}
	/* over time */
	time_step = sys_time_us();
	/* check */
	/* long */
	if( offset_v < 2500 )
	{
		offset_v ++ ;
		/* set */
		osc_set_offset(offset_v);
	}
}
/* VPOS- */
void osc_key_vpos_down_click(void)
{
	/* click */
	if( offset_v > 10 )
	{
		offset_v -= 10 ;
		/* set */
		osc_set_offset(offset_v);	
	}	
}
/* long */
void osc_key_vpos_down_long(void)
{
	static unsigned int time_step = 0;
	/* get time */
	if( sys_time_us() - time_step < 1 * 1000 )
	{
		return;
	}
	/* over time */
	time_step = sys_time_us();	
	/* long */
	if( offset_v > 0 )
	{
		offset_v -- ;
		/* set */
		osc_set_offset(offset_v);	
	}
}
/* TRIG+ */
void osc_key_trig_up_click(void)
{
	
}
/* long */
void osc_key_trig_up_long(void)
{
	
}
/* TRIG- */
void osc_key_trig_down_click(void)
{

}
/* long */
void osc_key_trig_down_long(void)
{
	
}










































