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
#include "osc_param.h"
#include "osc_cfg.h"
#include "osc.h"
//#include "osc_gpio.h"
#include "osc_ui.h"
//#include "osc_tim.h"
/* Private includes ----------------------------------------------------------*/
//FOS_INODE_REGISTER("osc_param",osc_param_heap_init,osc_param_config,0,5);
/* Private includes ----------------------------------------------------------*/
const osc_time_def osc_tim[] = 
{
	{
		.str = "M:1.25us",
		.osc_time = 1.25f , /* 1.25us */
		.osc_unit = OSC_UNIT_US,
		.osc_zoom_factor = 1,
	},
	{
		.str = "M:2.5us ",
		.osc_time = 2.5f , /* 2.5us */
		.osc_unit = OSC_UNIT_US,
		.osc_zoom_factor = 1,
	},
	{
		.str = "M:5us   ",
		.osc_time = 5 , /* 5us */
		.osc_unit = OSC_UNIT_US,
		.osc_zoom_factor = 1,
	},	
	{
		.str = "M:10us  ",
		.osc_time = 10 , /* 10us */
		.osc_unit = OSC_UNIT_US,
		.osc_zoom_factor = 1,
	},
	{
		.str = "M:25us  ",
		.osc_time = 25 , /* 10us */
		.osc_unit = OSC_UNIT_US,
		.osc_zoom_factor = 1,
	},
	{
		.str = "M:50us  ",
		.osc_time = 50 , /* 50us */
		.osc_unit = OSC_UNIT_US,
		.osc_zoom_factor = 1,
	},
	{
		.str = "M:100us ",
		.osc_time = 100 , /* 100us */
		.osc_unit = OSC_UNIT_US,
		.osc_zoom_factor = 1,
	},	
	{
		.str = "M:250us ",
		.osc_time = 250 , /* 250us */
		.osc_unit = OSC_UNIT_US,
		.osc_zoom_factor = 1,
	},
	{
		.str = "M:500us ",
		.osc_time = 500 , /* 500us */
		.osc_unit = OSC_UNIT_US,
		.osc_zoom_factor = 1,
	},	
	{
		.str = "M:1ms   ",
		.osc_time = 1 , /* 1ms */
		.osc_unit = OSC_UNIT_MS,
		.osc_zoom_factor = 1,
		.osc_ins = 10, /* 100ms */
	},
	{
		.str = "M:2.5ms ",
		.osc_time = 2.5 , /* 2.5ms */
		.osc_unit = OSC_UNIT_MS,
		.osc_zoom_factor = 1,
		.osc_ins = 5, /* 125ms */
	},	
	{
		.str = "M:5ms   ",
		.osc_time = 5 , /* 5ms */
		.osc_unit = OSC_UNIT_MS,
		.osc_zoom_factor = 1,
		.osc_ins = 5, /* 250ms */
	},	
	{
		.str = "M:10ms  ",
		.osc_time = 10 , /* 10ms */
		.osc_unit = OSC_UNIT_MS,
		.osc_zoom_factor = 1,
		.osc_ins = 3, /* 300ms */
	},	
	{
		.str = "M:25ms  ",
		.osc_time = 25 , /* 25ms */
		.osc_unit = OSC_UNIT_MS,
		.osc_zoom_factor = 1,
		.osc_ins = 2, /* 500ms */
	},	
	{
		.str = "M:50ms  ",
		.osc_time = 50 , /* 50ms */
		.osc_unit = OSC_UNIT_MS,
		.osc_zoom_factor = 1,
		.osc_ins = 2, /* 1000ms */
	},
};
/* voltage gain */
const osc_vol_scale_def osc_vol_scale_chn[] = 
{
	/* 0 */
	{
		.str = "500mV",
		.strX10 = "5V",
		.mv_int = 500,
		.gain_sel = 4,
	},
	/* 1 */
	{
		.str = "1.00V",
		.strX10 = "10V",
		.mv_int = 1000,
		.gain_sel = 6,
	},
	/* 2 */
	{
		.str = "2.00V",
		.strX10 = "20V",
		.mv_int = 2000,
		.gain_sel = 7,
	},
	/* 3 */
	{
		.str = "2.50V",
		.strX10 = "25V",
		.mv_int = 2500,
		.gain_sel = 5,
	},	
	/* 4 */
	{
		.str = "5.00V",
		.strX10 = "50V",
		.mv_int = 5000,
		.gain_sel = 1,
	},
	/* 5 */
	{
		.str = "10.0V",
		.strX10 = "100V",
		.mv_int = 10000,
		.gain_sel = 2,
	},
};
/* set osc V pos */
void osc_set_vol_scale(unsigned char inc_dec)
{
	/* get run msg */
	OSC_RUN_MSG_DEF * msg = osc_run_msg();
	/* leng */
	unsigned char leng = sizeof(osc_vol_scale_chn) / sizeof(osc_vol_scale_chn[0]);
	/* ces */
	if( inc_dec > 0 )
	{
		/* inc */
		if( msg->v_scale < leng - 1 )
		{
			msg->v_scale ++;
		}
		else
		{
			msg->v_scale = leng - 1;
		}
	}
	else
	{
		/* dec */
		if( msg->v_scale > 0 )
		{
			msg->v_scale --;
		}
		else
		{
			msg->v_scale = 0;
		}
	}
  /* set */
	unsigned char index = msg->v_scale;
	/* check */
//	osc_gain_sel(osc_vol_scale_chn[index].gain_sel);
	/* set text */
	osc_show_vol_scale_text(osc_vol_scale_chn[index].str);
	/* end of function */
}
/* set default vol scale text */
void osc_set_default_vol_scale(void)
{
	/* get run msg */
	OSC_RUN_MSG_DEF * msg = osc_run_msg();	
  /* set */
	unsigned char index = msg->v_scale;
	/* check */
//	osc_gain_sel(osc_vol_scale_chn[index].gain_sel);
	/* set text */
	osc_show_vol_scale_text(osc_vol_scale_chn[index].str);
	/* end of function */	
}
/* cal arr */
unsigned int osc_arr_pulse(unsigned char ind)
{
	/* set psc and arr */
	draw_area_def * area = get_draw_area_msg();	
	/* psc */
	unsigned int arr = 0;
	/* get the */
	if( osc_tim[ind].osc_unit == OSC_UNIT_US )
	{
		/* calbrate the psc num */
		arr = (unsigned int)((float)OSC_BASE_CLOCK * osc_tim[ind].osc_time / (float)area->pixel_horizontal);
	}
	else if( osc_tim[ind].osc_unit == OSC_UNIT_MS )
	{
		arr = (unsigned int)((float)OSC_BASE_CLOCK * 1000 * osc_tim[ind].osc_time / (float)area->pixel_horizontal);
	}
	else
	{
		/* unit = s , can not supply now */
	  return 0xffff;
	}	
	/* return */
	return arr;
}
/* set tim time */
void osc_scan_time_scale(unsigned char inc_dec)
{
	/* get run msg */
	OSC_RUN_MSG_DEF * msg = osc_run_msg();
	/* leng */
	unsigned char leng = sizeof(osc_tim) / sizeof(osc_tim[0]);
	/* ces */
	if( inc_dec > 0 )
	{
		/* inc */
		if( msg->scan_time < leng - 1 )
		{
			msg->scan_time ++;
		}
		else
		{
			msg->scan_time = leng - 1;
		}
	}
	else
	{
		/* dec */
		if( msg->scan_time > 0 )
		{
			msg->scan_time --;
		}
		else
		{
			msg->scan_time = 0;
		}
	}
  /* set */
	unsigned char index = msg->scan_time;	
	/* set text */
	osc_show_scan_time_text(osc_tim[index].str);
  /* get arr */
	unsigned int arr = osc_arr_pulse(index);
	/* set */
//	osc_set_tim_arr(arr);
	/* end of function */
}
/* set default ds */
void osc_default_scan_time(void)
{
	/* get run msg */
	OSC_RUN_MSG_DEF * msg = osc_run_msg();	
  /* set */
	unsigned char index = msg->scan_time;	
	/* set text */
	osc_show_scan_time_text(osc_tim[index].str);
  /* get arr */
	unsigned int arr = osc_arr_pulse(index);
	/* set */
//	osc_set_tim_arr(arr);
	/* end of function */
}







































