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
#ifndef __OSC_KEY_H__
#define __OSC_KEY_H__	
/* decleare */
/* function declare */
static int osc_key_heap_init(void);
static int osc_key_config(void);
/* task */
void osc_key_auto_click(void);
void osc_key_auto_long(void);
void osc_key_save_click(void);
void osc_key_save_long(void);
void osc_key_menu_click(void);
void osc_key_menu_long(void);
void osc_key_run_click(void);
void osc_key_run_long(void);
void osc_key_up_click(void);
void osc_key_up_long(void);
void osc_key_down_click(void);
void osc_key_down_long(void);
void osc_key_left_click(void);
void osc_key_left_long(void);
void osc_key_right_click(void);
void osc_key_right_long(void);
void osc_key_vpos_up_click(void);
void osc_key_vpos_up_long(void);
void osc_key_vpos_down_click(void);
void osc_key_vpos_down_long(void);
void osc_key_trig_up_click(void);
void osc_key_trig_up_long(void);
void osc_key_trig_down_click(void);
void osc_key_trig_down_long(void);
/* end of files */

#endif













