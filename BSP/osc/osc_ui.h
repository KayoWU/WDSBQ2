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

#ifndef __OSC_UI_H__
#define __OSC_UI_H__

#include "gui.h"

/* Includes ------------------------------------------------------------------*/
void osc_show_vol_scale_text(char * str);
void osc_show_scan_time_text(char * str);
void osc_show_rsw(unsigned char sta);
void osc_ui_set_dcac(unsigned char dcac);
void osc_ui_set_trig_type(unsigned char trty);
void osc_ui_set_trig_edge(unsigned char edge);
void osc_ui_v_str(char * str);
void osc_ui_t_offset_str(char * str);
void osc_ui_version_str(char * str);
void osc_ui_math_swi(unsigned char math_swi);
/* Private includes ----------------------------------------------------------*/
void myosc_create_ui(void);
#endif

