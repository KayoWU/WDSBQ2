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
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
/* Includes ------------------------------------------------------------------*/
#include "fos.h"
#include "osc_api.h"
#include "osc.h"
#include "ad9226.h"
/* init */
extern unsigned char SRC_Buffer[];
extern int8_t Y_mode;
/* flag */
//static int dmaf = 0;
extern volatile int8_t flag_ad;
/* IRQ */
////void DMA1_Channel2_IRQHandler(void)
////{
////  /* Test on DMA1 Channel6 Transfer Complete interrupt */
////  if(DMA_GetITStatus(DMA1_INT_TC2))
////  {
////		/* check */
////		dmaf = 1;
////    /* Clear DMA1 Channel6 Half Transfer, Transfer Complete and Global interrupt pending bits */
////    DMA_ClearITPendingBit(DMA1_INT_TC2);
////  }
//}
/* DMA transfer ok */
int osc_api_dmaf(void)
{
	/* check */
	if( flag_ad )
	{
		AD9226_process();
		/* return 1 */
		return FS_OK;
	}
	else
	{
		return FS_ERR;
	}
}
/* trig read */
int osc_trig_read(unsigned short * ch1_m,int trig_type,int trig_source)
{ 
	/* ret tes */
	int ret = FS_ERR;
	/* copy data */
	osc_create_analog_data((unsigned char *)SRC_Buffer,ch1_m);
	/* end */
	return ret ;
}
/* create analog data to display dev */
static void osc_create_analog_data(unsigned char * ch1_o,unsigned short * ch1_m)
{
	/* get draw area */
	draw_area_def * area = get_draw_area_msg();
	/* pos */
	unsigned char * ch1_pos;
	/* check ins */
	ch1_pos = ch1_o;
	/* create the data */
  for( int i = 0 ; i < area->total_pixel_h ; i ++ )
	{
		/* create the ddtd */
		ch1_m[i] = area->total_pixel_v - (float)(ch1_pos[i]) / 255.0f * area->total_pixel_v;
//		MyVerticalCtrl
//		if(Y_mode==1)
//		{
//			ch1_m[i] = (ch1_m[i]-(area->total_pixel_v/2))*20+(area->total_pixel_v/2);
//		}
	}
}





























