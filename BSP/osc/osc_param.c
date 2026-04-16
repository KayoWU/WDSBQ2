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
#include "string.h"
#include "osc.h"
/* Private includes ----------------------------------------------------------*/
FOS_INODE_REGISTER("osc_param",osc_param_heap_init,osc_param_config,0,5);
/* test param */
static OSC_RUN_MSG_DEF run_msg;
/* heap init */
static int osc_param_heap_init(void)
{
	/* get msg */
	draw_area_def * area = get_draw_area_msg();
	/* memset */
	memset(&run_msg,0,sizeof(run_msg));
	/* set default param */
	run_msg.c_dcac = DCAC_DC;
	run_msg.trig_edge = TRIG_EDGE_RISING;
	run_msg.trig_type = TRIG_TYPE_AUTO;
	/* pos v */
	run_msg.v_pos = area->start_pos_y + area->total_pixel_v / 2 - 6 ;
	/* trig pos */
	run_msg.trig_pos = run_msg.v_pos - area->pixel_vertiacl;
	/* offset */
	run_msg.v_offset = 0;
	/* set */
	run_msg.v_scale = 2;
	/* time */
	run_msg.scan_time = 5;
	/* run or stop */
	run_msg.run_sta = OSC_RUN;
	/* nothing to do */
	return FS_OK;
}
/* init */
static int osc_param_config(void)
{
	/* nothing to do */
	return FS_OK;
}
/* return run msg */
OSC_RUN_MSG_DEF * osc_run_msg(void)
{
	return &run_msg;
}

void myosc_param_heap_init(void)
{
	osc_param_heap_init();
}






