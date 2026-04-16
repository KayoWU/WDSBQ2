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
#ifndef __OSC_PARAM_H__
#define __OSC_PARAM_H__	
/* decleare */
static int osc_param_heap_init(void);
static int osc_param_config(void);
/* fd */
#define DCAC_DC           (0)
#define DCAC_AC           (1)
/* check */
#define TRIG_TYPE_AUTO    (0)
#define TRIG_TYPE_NORMAL  (1)
#define TRIG_TYPE_SINGLE  (2)
/* check */
#define TRIG_EDGE_RISING  (0)
#define TRIG_EDGE_FALLING (1)
/* RUN oR STOP or Wait */
#define OSC_RUN           (0)
#define OSC_STOP          (1)
#define OSC_WAIT          (2)
#define OSC_ARMED         (3)
#define OSC_TRIGD         (4)
/* osc506 run msg */
typedef struct
{
	unsigned short trig_pos;
	unsigned short v_pos;
	unsigned short h_pos;
	signed   short v_offset;
	unsigned char scan_time;
	unsigned char v_scale;
	unsigned char trig_type;
	unsigned char trig_edge;
	unsigned char c_dcac;
	unsigned char run_sta;
	unsigned char math;
}OSC_RUN_MSG_DEF;
/* end of files */

OSC_RUN_MSG_DEF * osc_run_msg(void);


void myosc_param_heap_init(void);
#endif













