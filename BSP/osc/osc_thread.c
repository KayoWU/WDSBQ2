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
#include "osc_api.h"
#include "string.h"
#include "osc_line.h"
#include "osc_cfg.h"
#include "osc_param.h"
#include "osc_ui.h"

#include "main.h"
#include "ad9226.h"

/* functions declare */
void osc_thread(void);
static int osc_thead_init(void);
/* Includes ------------------------------------------------------------------*/
FOS_TSK_REGISTER(osc_thread,PRIORITY_IDLE,100); /* gui detecter task run as idle */
FOS_INODE_REGISTER("osc_thread",0,osc_thead_init,0,9);
/* line_buffer */
static unsigned short line_buffer_ch1[2][800];
static unsigned short line_buffer_ch2[2][800];
/* cnt p */
static unsigned int cnt_p = 0;

extern volatile int8_t flag_ad;
extern TIM_HandleTypeDef htim1;
extern uint32_t AD9226_Rec_Buf[];
extern int8_t X_mode;
/* upload default setting */
static int osc_thead_init(void)
{
	/* get run msg */
	OSC_RUN_MSG_DEF * msg = osc_run_msg();	
	/* create */
	for( int i = 0 ; i < 480 ; i ++ )
	{
		/* create */
		line_buffer_ch2[0][i] = i % 100 + 50; 
		line_buffer_ch2[1][i] = i % 100 + 50; 
	}
	/* set default param */
	osc_set_default_vol_scale();
	osc_default_scan_time();
	/* set run or stop */
	osc_show_rsw(msg->run_sta);
	/* return as usual */
	return FS_OK;
}
/* delay for yuhui */
static void delay_us_yo(unsigned int t)
{
	t *=100;
	
	while(t--);
}
/* gui task */
void osc_thread(void)
{
	/* nothing to do */
	if( osc_api_dmaf() == FS_ERR )
	{
		return; // not use to deal
	}
	/* ok we've some data , stop the clock first */
	int ret = osc_trig_read(line_buffer_ch1[cnt_p%2],0,0);
	/* show line ch1 */
	osc_create_lines(line_buffer_ch1[cnt_p%2],0,cnt_p%2,0,2*(X_mode+1));
//	osc_create_lines(line_buffer_ch2[cnt_p%2],0,cnt_p%2,1,2);
	/* clear the ch lines */
	if( cnt_p >= 1  )
	{
		/* hold on a while */
//		delay_us_yo(20);
		/* select one group */
		if( cnt_p % 2 )
		{
			/* ch1 enable */		
			osc_create_lines(line_buffer_ch1[0],1,0,0,2*(X_mode+1));
//			osc_create_lines(line_buffer_ch2[0],1,0,1,2);
		}
		else
		{	
			osc_create_lines(line_buffer_ch1[1],1,1,0,2*(X_mode+1));
//			osc_create_lines(line_buffer_ch2[1],1,1,1,2);
		}
	}	
	/* incremer */
	cnt_p++;
	/* reset */
	//osc_dma_restart(0);
	
	AD9226_HAL_TIM_DMABurst_MultiReadStart(&htim1, TIM_DMABASE_ARR, TIM_DMA_UPDATE, (uint32_t *)AD9226_Rec_Buf, 15, AD_BUF_SIZE);
	flag_ad=0;
	/* rest */
}
/* void line clear */
void osc_clear_all_lines(void)
{
//	osc_clear_screen(dev);
//	/* reset lows */
//	osc_lows_reset();
}

void myosc_thead_init(void)
{
	osc_thead_init();
}



































